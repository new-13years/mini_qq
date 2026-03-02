/**
 * @file filesocketworker.cpp
 * @brief 文件传输Socket工作线程实现
 * @details 实现文件传输的核心逻辑，包括文件接收、转发、头像更新等功能
 */

#include "filesocketworker.h"
#include "linksql.h"
#include "imagehelper.h"  // 添加图片处理辅助类（兼容Windows 11）

/**
 * @brief 构造函数
 * @param socketDescriptor Socket描述符
 * @details 保存Socket描述符供后续使用
 */
FileSocketWorker::FileSocketWorker(qintptr socketDescriptor):m_socketDescriptor(socketDescriptor){
    // setAutoDelete(true);  // 预留的自动删除选项
}

/**
 * @brief 线程运行函数
 * @details 初始化文件传输Socket，设置信号槽连接，启动事件循环
 *          - 创建并配置Socket
 *          - 连接readyRead信号处理数据接收
 *          - 连接disconnected信号处理断开连接
 *          - 启动事件循环保持线程运行
 */
void FileSocketWorker::run()
{
    // 创建文件传输Socket
    filesocket=new QTcpSocket();
    
    // 设置Socket描述符
    if (!filesocket->setSocketDescriptor(m_socketDescriptor)) {
        qWarning() << "Failed to set socket descriptor:" << filesocket->errorString();
        delete filesocket;
        filesocket = nullptr;
        return;
    }
    
    // 连接数据接收信号
    connect(filesocket,&QTcpSocket::readyRead,this,[=](){
        qDebug()<<"-------------有新文件数据"<<'\n';
        filereaddata(filesocket);
    });
    
    // 启动事件循环
    QEventLoop loop;
    connect(filesocket, &QTcpSocket::disconnected, [&](){
        qDebug()<<"文件线程结束11111111111111"<<'\n';
        loop.quit();
    });
    loop.exec();
}

/**
 * @brief 打包文件数据并发送
 * @param chunk 文件数据块
 * @param fileid 文件ID
 * @param mark Socket标识
 * @param toid 目标用户ID
 * @details 将文件数据打包成协议格式：[文件ID(8字节)][数据长度(8字节)][数据内容]
 *          如果目标用户在线，直接发送；否则加入离线消息队列
 */
void FileSocketWorker::packingfile(const QByteArray &chunk, qint64 fileid, QString mark, int toid)
{
    // 构建文件数据包头部
    QByteArray header;
    qint64 m_fileid=qToBigEndian<qint64>(fileid);      // 文件ID转大端序
    qint64 len=qToBigEndian<qint64>(chunk.size());     // 数据长度转大端序
    header.append(reinterpret_cast<const char*>(&m_fileid), sizeof(m_fileid));
    header.append(reinterpret_cast<const char*>(&len), sizeof(len));
    header.append(chunk);
    
    // 获取目标用户的文件传输Socket
    QTcpSocket *filetcp=socketmap[mark].filesocket;
    
    if(filetcp!=NULL){
        // 用户在线，直接发送
        filetcp->write(header);
    }else{
        // 用户离线，加入离线消息队列
        qDebug()<<"文件加入队列"<<'\n';
        
        // 更新在线状态映射
        vismapmutex.lock();
        if(!vismap[toid]){
            B *b=new B;
            offlinemsgmap.insert(toid,b);
        }
        vismap[toid]=1;
        vismapmutex.unlock();
        
        // 将消息加入离线队列
        offlinemsgmapmutex.lock();
        offlinemsgmap[toid]->mutex->lock();
        if(offlinemsgmap[toid]->queue==NULL){
            QQueue<QByteArray>* newqueue=new QQueue<QByteArray>;
            offlinemsgmap[toid]->queue=newqueue;
        }
        
        // 构建离线消息数据包：[类型标识(4字节)][文件数据]
        QByteArray newdata;
        int p=2;  // 类型2表示文件数据
        newdata.append(reinterpret_cast<const char*>(&p), sizeof(int));
        newdata.append(header);
        offlinemsgmap[toid]->queue->enqueue(newdata);
        offlinemsgmap[toid]->mutex->unlock();
        offlinemsgmapmutex.unlock();
    }
}

/**
 * @brief 打包JSON数据并发送
 * @param json JSON对象
 * @param msgtcp 消息Socket指针
 * @details 将JSON对象序列化为紧凑格式，添加长度头部后发送
 *          数据格式：[JSON长度(8字节)][JSON数据]
 */
void FileSocketWorker::packintjson(const QJsonObject &json, QTcpSocket *msgtcp)
{
    // 将JSON对象序列化为紧凑格式
    QJsonDocument doc(json);
    QByteArray m_data;
    m_data = doc.toJson(QJsonDocument::Compact);
    
    // 添加长度头部（大端序）
    qint64 len = qToBigEndian<qint64>(m_data.size());
    QByteArray newdata(reinterpret_cast<const char*>(&len), sizeof(len));
    newdata.append(m_data);
    
    // 发送数据
    msgtcp->write(newdata);
    msgtcp->flush();
    qDebug()<<"json发送完成"<<'\n';
}

/**
 * @brief 发送图片数据
 * @param id 目标用户ID
 * @param fileid 文件ID
 * @param data 图片数据
 * @details 根据用户ID查找对应的Socket标识，然后打包发送图片数据
 */
void FileSocketWorker::sendpix(int id, qint64 fileid, QByteArray data)
{
    QString filemark=idmarkmap[id];
    packingfile(data,fileid,filemark,id);
}

/**
 * @brief 文件数据读取处理函数
 * @param filetcp 文件传输Socket指针
 * @details 处理文件Socket接收到的数据，支持多种传输模式：
 *          
 *          协议格式：[标识(8字节)][具体数据...]
 *          
 *          标识类型：
 *          - mark=0: Socket绑定
 *            格式：[0][JSON长度][JSON数据]
 *            功能：将文件Socket与用户标识绑定
 *          
 *          - mark=1: 文件接收（包括头像更新）
 *            格式：[1][文件ID][用户ID][数据长度][文件数据]
 *            功能：接收文件数据，支持分块传输和头像更新
 *          
 *          - mark=2: 文件转发
 *            格式：[2][目标用户ID][文件ID][数据长度][文件数据]
 *            功能：将文件数据转发给指定用户
 *          
 *          - mark=3: 群组文件分发
 *            格式：[3][群组ID][发送者ID][文件ID][数据长度][文件数据]
 *            功能：将文件数据分发给群组所有成员（除发送者外）
 */
void FileSocketWorker::filereaddata(QTcpSocket *filetcp)
{
    while(filetcp->bytesAvailable()>0){
        // 检查是否有足够的数据读取标识
        if(filetcp->bytesAvailable()<static_cast<qint64>(sizeof(qint64)*2)){
            return;
        }
        
        // 读取标识字段
        qint64 mark;
        filetcp->read(reinterpret_cast<char*>(&mark), sizeof(mark));
        mark = qFromBigEndian(mark);
        
        // ========== 模式0：Socket绑定 ==========
        if(mark==0){
            // 读取JSON数据长度
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len = qFromBigEndian(len);
            
            // 等待接收完整的JSON数据
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            
            // 读取并解析JSON数据
            QByteArray data = filetcp->read(len);
            QJsonDocument doc=QJsonDocument::fromJson(data);
            QJsonObject request = doc.object();
            QString filemark = request["mark"].toString();
            
            // 将文件Socket与用户标识绑定
            QMutexLocker locker(&socketmapmutex);
            socketmap[filemark].filesocket=filetcp;
            qDebug()<<filemark<<"文件套接字绑定完成1111111111111111"<<"\n";

        }
        // ========== 模式1：文件接收（包括头像更新） ==========
        else if(mark==1){
            // 读取文件ID
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            
            // 读取用户ID
            qint64 id;
            filetcp->read(reinterpret_cast<char*>(&id), sizeof(id));
            id=qFromBigEndian(id);
            
            // 获取用户的文件传输队列
            queuemapmutex.lock();
            QQueue<FileTransferContext>*queue=queuemap[id];
            queuemapmutex.unlock();
            
            // 读取数据长度
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            
            // 等待接收完整的文件数据块
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);

            // 在队列中查找对应的文件传输任务
            FileTransferContext *ctx=NULL;
            for(auto &task:*queue){
                if(fileid==task.fileId){
                    ctx=&task;
                    break;
                }
            }
            
            // 如果没有找到任务，创建新任务
            if(ctx==NULL){
                FileTransferContext newctx;
                newctx.fileId=fileid;
                newctx.type="unknow";
                newctx.totalSize=-1;
                newctx.receivedSize=0;
                
                // 加锁后将新任务加入队列
                mutexmutex.lock();
                QMutex *usermutes=mutexmap[id];
                mutexmutex.unlock();
                usermutes->lock();
                queue->enqueue(newctx);
                ctx=&queue->last();
                usermutes->unlock();
            }
            
            // 累积接收的数据
            ctx->receivedSize += data.size();
            ctx->data.append(data);
            
            // 检查文件是否接收完成
            if(ctx->totalSize > 0 && ctx->receivedSize >= ctx->totalSize){
                qDebug() << "✅ 文件接收完成！用户ID:" << id << "文件ID:" << fileid 
                         << "总大小:" << ctx->totalSize << "字节" << "类型:" << ctx->type;
                
                // ========== 处理头像更新 ==========
                if(ctx->type == "updateinformation"){
                    // 检测图片格式（通过文件头）
                    QString imageFormat = "png";  // 默认格式
                    
                    if(ctx->data.size() >= 4){
                        // PNG格式：89 50 4E 47
                        if(ctx->data.startsWith("\x89PNG")){
                            imageFormat = "png";
                        }
                        // JPEG格式：FF D8 FF
                        else if(ctx->data.startsWith("\xFF\xD8\xFF")){
                            imageFormat = "jpg";
                        }
                        // GIF格式：47 49 46 38
                        else if(ctx->data.startsWith("GIF8")){
                            imageFormat = "gif";
                        }
                        // BMP格式：42 4D
                        else if(ctx->data.startsWith("BM")){
                            imageFormat = "bmp";
                        }
                    }
                    
                    // 构建文件路径
                    QString fileName = "usericon/" + QString::number(id) + "." + imageFormat;
                    QFile file(fileName);
                    
                    // 确保usericon目录存在
                    QDir dir;
                    if(!dir.exists("usericon")){
                        dir.mkpath("usericon");
                        qDebug() << "📁 创建usericon目录";
                    }
                    
                    // 删除旧的头像文件（可能是不同格式）
                    QStringList oldFormats = {"png", "jpg", "jpeg", "gif", "bmp"};
                    for(const QString &fmt : oldFormats){
                        QString oldFile = "usericon/" + QString::number(id) + "." + fmt;
                        if(QFile::exists(oldFile) && oldFile != fileName){
                            QFile::remove(oldFile);
                            qDebug() << "🗑️ 删除旧头像文件:" << oldFile;
                        }
                    }
                    
                    // 保存新头像文件
                    if(file.open(QIODevice::WriteOnly)){
                        qint64 written = file.write(ctx->data);
                        file.close();
                        
                        if(written == ctx->data.size()){
                            qDebug() << "✅ 头像文件保存成功:" << file.fileName() 
                                     << "格式:" << imageFormat << "大小:" << written << "字节";
                        }else{
                            qDebug() << "❌ 头像文件保存失败，写入字节数不匹配:" 
                                     << written << "/" << ctx->data.size();
                        }
                    }else{
                        qDebug() << "❌ 无法打开文件进行写入:" << file.fileName() 
                                 << "错误:" << file.errorString();
                    }
                }
                
                // 获取用户互斥锁
                mutexmutex.lock();
                QMutex *usermutes = mutexmap[id];
                mutexmutex.unlock();
                usermutes->lock();
                
                // ========== 通知好友头像更新 ==========
                if(ctx->type == "updateinformation"){
                    LinkSQL sql;
                    
                    // 为每个好友发送头像更新通知
                    connect(&sql, &LinkSQL::frienddata, this, [=](int friendid, QString friendname){
                        Q_UNUSED(friendname);
                        
                        QByteArray ctxdata = ctx->data;
                        QString friendmark = idmarkmap[friendid];
                        QTcpSocket *msgtcp = socketmap[friendmark].msgsocket;
                        
                        // 构建头像更新通知JSON
                        QJsonObject json;
                        json["type"] = "friendpicturechanged";
                        json["friendid"] = id;
                        json["fileid"] = ctx->fileId;
                        json["size"] = ctx->totalSize;
                        
                        // 发送JSON头部
                        if(msgtcp != NULL){
                            packintjson(json, msgtcp);
                        }
                        
                        // 分块发送头像文件数据
                        QDataStream stream(&ctxdata, QIODevice::ReadOnly);
                        const qint64 CHUNK_SIZE = 1024 * 50;  // 每次发送50KB
                        
                        qDebug() << "📤 向好友发送头像文件 - 好友ID:" << friendid;
                        
                        while(!stream.atEnd()){
                            QByteArray newdata(CHUNK_SIZE, 0);
                            qint64 bytesRead = stream.readRawData(newdata.data(), CHUNK_SIZE);

                            // 调整最后一块的大小
                            if (bytesRead < CHUNK_SIZE) {
                                newdata.resize(bytesRead);
                            }
                            
                            // 打包并发送文件块
                            packingfile(newdata, ctx->fileId, idmarkmap[friendid], friendid);
                        }
                        
                        qDebug() << "✅ 头像文件发送完毕 - 好友ID:" << friendid;
                    });
                    
                    // 查询所有好友并触发信号
                    sql.selectfriend(id);
                }
                
                // 从队列中移除已完成的传输任务
                queue->removeAll(*ctx);
                usermutes->unlock();
            }
        }
        // ========== 模式2：文件转发 ==========
        else if(mark==2){
            // 读取目标用户ID
            qint64 toid;
            filetcp->read(reinterpret_cast<char*>(&toid), sizeof(toid));
            toid = qFromBigEndian(toid);
            qDebug()<<"-------------------把信息转发给  "<<toid<<'\n';
            
            // 读取文件ID
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            
            // 读取数据长度
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            
            // 等待接收完整数据
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);
            
            // 转发给目标用户
            QString filemark=idmarkmap[toid];
            packingfile(data,fileid,filemark,toid);
        }
        // ========== 模式3：群组文件分发 ==========
        else if(mark==3){
            // 读取群组ID
            qint64 groupchatid;
            filetcp->read(reinterpret_cast<char*>(&groupchatid), sizeof(groupchatid));
            groupchatid = qFromBigEndian(groupchatid);
            
            // 读取发送者ID
            qint64 senderid;
            filetcp->read(reinterpret_cast<char*>(&senderid), sizeof(senderid));
            senderid = qFromBigEndian(senderid);
            
            // 读取文件ID
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            
            // 读取数据长度
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            
            // 等待接收完整数据
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);
            
            // 查询群组成员并分发文件
            LinkSQL sql;
            connect(&sql,&LinkSQL::groupmembersid,[=](int groupchat,int id,bool path,QString name){
                Q_UNUSED(groupchat);
                Q_UNUSED(path);
                Q_UNUSED(name);
                
                // 发送给除发送者外的所有群成员
                if(id!=senderid){
                    sendpix(id,fileid,data);
                }
            });
            sql.selectgroupmembers(groupchatid);
        }
    }
}
{
    while(filetcp->bytesAvailable()>0){
        if(filetcp->bytesAvailable()<static_cast<qint64>(sizeof(qint64)*2)){
            return;
        }
        qint64 mark;
        filetcp->read(reinterpret_cast<char*>(&mark), sizeof(mark));
        mark = qFromBigEndian(mark);
        if(mark==0){
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len = qFromBigEndian(len);
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);
            QJsonDocument doc=QJsonDocument::fromJson(data);
            QJsonObject request = doc.object();
            QString filemark = request["mark"].toString();
            QMutexLocker locker(&socketmapmutex);
            socketmap[filemark].filesocket=filetcp;
            qDebug()<<filemark<<"文件套接字绑定完成1111111111111111"<<"\n";

        }else if(mark==1){
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            qint64 id;
            filetcp->read(reinterpret_cast<char*>(&id), sizeof(id));
            id=qFromBigEndian(id);
            queuemapmutex.lock();
            QQueue<FileTransferContext>*queue=queuemap[id];
            queuemapmutex.unlock();
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);

            FileTransferContext *ctx=NULL;
            for(auto &task:*queue){
                if(fileid==task.fileId){
                    ctx=&task;
                    break;
                }
            }
            if(ctx==NULL){//没有找到任务，在此创建任务
                FileTransferContext newctx;
                newctx.fileId=fileid;
                newctx.type="unknow";
                newctx.totalSize=-1;
                newctx.receivedSize=0;
                mutexmutex.lock();
                QMutex *usermutes=mutexmap[id];
                mutexmutex.unlock();
                usermutes->lock();
                queue->enqueue(newctx);
                ctx=&queue->last();
                usermutes->unlock();
            }
            
            // 累积数据，在接收完成后再保存
            // 累加接收的数据大小
            ctx->receivedSize += data.size();
            ctx->data.append(data);
            
            // 检查文件是否接收完成
            if(ctx->totalSize > 0 && ctx->receivedSize >= ctx->totalSize){
                qDebug() << "✅ 文件接收完成！用户ID:" << id << "文件ID:" << fileid 
                         << "总大小:" << ctx->totalSize << "字节" << "类型:" << ctx->type;
                
                // 如果是头像更新，使用ImageHelper安全保存（兼容Windows 11）
                if(ctx->type == "updateinformation"){
                    // 检测图片格式
                    QString format = ImageHelper::detectImageFormat(ctx->data);
                    qDebug() << "📷 检测到图片格式:" << format;
                    
                    // 使用ImageHelper安全保存（自动转换为JPEG，清理iCCP）
                    QString basePath = "usericon/" + QString::number(id);
                    QString savedPath = ImageHelper::saveImageSafely(ctx->data, basePath, id);
                    
                    if(savedPath.isEmpty()){
                        qDebug() << "❌ 头像保存失败，用户ID:" << id;
                    } else {
                        qDebug() << "✅ 头像保存成功（已清理iCCP，兼容Win11）:" << savedPath;
                        
                        // 更新数据库中的路径
                        // 注意：数据库中的路径应该更新为实际保存的路径
                    }
                }
                
                // 获取用户互斥锁
                mutexmutex.lock();
                QMutex *usermutes = mutexmap[id];
                mutexmutex.unlock();
                usermutes->lock();
                
                // 如果是头像更新，通知所有好友
                if(ctx->type == "updateinformation"){
                    LinkSQL sql;
                    
                    // 清理图片数据并转换为JPEG（发送给客户端）
                    QByteArray cleanData = ImageHelper::cleanAndConvertToJPEG(ctx->data);
                    
                    if(cleanData.isEmpty()){
                        qDebug() << "⚠️  图片清理失败，使用原始数据";
                        cleanData = ctx->data;
                    }
                    
                    // 连接信号：为每个好友发送头像更新通知
                    connect(&sql, &LinkSQL::frienddata, this, [=](int friendid, QString friendname){
                        Q_UNUSED(friendname);
                        
                        QString friendmark = idmarkmap[friendid];
                        QTcpSocket *msgtcp = socketmap[friendmark].msgsocket;
                        
                        // 构建头像更新通知JSON
                        QJsonObject json;
                        json["type"] = "friendpicturechanged";
                        json["friendid"] = id;
                        json["fileid"] = ctx->fileId;
                        json["size"] = static_cast<double>(cleanData.size());  // 使用清理后的大小
                        
                        // 发送JSON头部
                        if(msgtcp != NULL){
                            packintjson(json, msgtcp);
                        }
                        
                        // 分块发送清理后的头像文件数据
                        QDataStream stream(&cleanData, QIODevice::ReadOnly);
                        const qint64 CHUNK_SIZE = 1024 * 50;  // 每次发送50KB
                        
                        qDebug() << "📤 向好友发送头像文件（已清理iCCP）- 好友ID:" << friendid;
                        
                        while(!stream.atEnd()){
                            QByteArray newdata(CHUNK_SIZE, 0);
                            qint64 bytesRead = stream.readRawData(newdata.data(), CHUNK_SIZE);

                            // 调整最后一块的大小
                            if (bytesRead < CHUNK_SIZE) {
                                newdata.resize(bytesRead);
                            }
                            
                            // 打包并发送文件块
                            packingfile(newdata, ctx->fileId, idmarkmap[friendid], friendid);
                        }
                        
                        qDebug() << "✅ 头像文件发送完毕 - 好友ID:" << friendid;
                    });
                    
                    // 查询所有好友并触发上面的信号
                    sql.selectfriend(id);
                }
                
                // 从队列中移除已完成的传输任务
                queue->removeAll(*ctx);
                usermutes->unlock();
            }
        }else if(mark==2){
            qint64 toid;
            filetcp->read(reinterpret_cast<char*>(&toid), sizeof(toid));
            toid = qFromBigEndian(toid);
            qDebug()<<"-------------------把信息转发给  "<<toid<<'\n';
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);
            QString filemark=idmarkmap[toid];
            packingfile(data,fileid,filemark,toid);
        }else if(mark==3){
            qint64 groupchatid;
            filetcp->read(reinterpret_cast<char*>(&groupchatid), sizeof(groupchatid));
            groupchatid = qFromBigEndian(groupchatid);
            qint64 senderid;
            filetcp->read(reinterpret_cast<char*>(&senderid), sizeof(senderid));
            senderid = qFromBigEndian(senderid);
            qint64 fileid;
            filetcp->read(reinterpret_cast<char*>(&fileid), sizeof(fileid));
            fileid=qFromBigEndian(fileid);
            qint64 len;
            filetcp->read(reinterpret_cast<char*>(&len), sizeof(len));
            len=qFromBigEndian(len);
            while (filetcp->bytesAvailable() < len) {
                if (!filetcp->waitForReadyRead(1000)) break;
            }
            QByteArray data = filetcp->read(len);
            LinkSQL sql;
            connect(&sql,&LinkSQL::groupmembersid,[=](int groupchat,int id,bool path,QString name){
                Q_UNUSED(groupchat);
                Q_UNUSED(path);
                Q_UNUSED(name);
                if(id!=senderid){
                    sendpix(id,fileid,data);
                }
            });
            sql.selectgroupmembers(groupchatid);
        }
    }
}
