#include "linksql.h"
#include<QCoreApplication>
#include<QLibraryInfo>
#include<QDir>
#include<QFileInfo>
#include<QPluginLoader>
QThreadStorage<QSqlDatabase*> threadDBStorage;
LinkSQL::LinkSQL(QObject *parent)
    : QObject{parent}
{
    qInfo()<<"Qt插件搜索路径:"<<QCoreApplication::libraryPaths();
    qInfo()<<"Qt插件目录:"<<QLibraryInfo::path(QLibraryInfo::PluginsPath);
    qInfo()<<"可用SQL驱动:"<<QSqlDatabase::drivers();
    qInfo()<<"QMYSQL可用:"<<QSqlDatabase::isDriverAvailable("QMYSQL");
    QString pluginPath = QDir(QLibraryInfo::path(QLibraryInfo::PluginsPath)).filePath("sqldrivers/qsqlmysql.dll");
    qInfo()<<"QMYSQL插件路径:"<<pluginPath;
    qInfo()<<"QMYSQL插件存在:"<<QFileInfo::exists(pluginPath);
    QPluginLoader loader(pluginPath);
    if(!loader.load()){
        qWarning()<<"QMYSQL插件加载失败:"<<loader.errorString();
    }else{
        qInfo()<<"QMYSQL插件加载成功";
    }
    sql = createConnection();
    if(!sql.open()){
        qWarning()<<"数据库连接错误";
        return;
    }else{
        qDebug()<<"打开成功"<<'\n';
    }
}


QSqlDatabase LinkSQL::createConnection()
{
    QString connName = QString("conn_%1").arg(quintptr(QThread::currentThreadId()));//用线程地址生成唯一的连接id
    if (!QSqlDatabase::contains(connName)) {
        QSqlDatabase *db = new QSqlDatabase(QSqlDatabase::addDatabase("QMYSQL", connName));
        db->setHostName("localhost");
        db->setUserName("root");
        db->setPort(3306);
        db->setPassword("huawei@123");
        db->setDatabaseName("test");
        if (!db->open()) {
            qCritical() << "Failed to open database:" << db->lastError();
            return QSqlDatabase();
        }else{
            threadDBStorage.setLocalData(db);
        }
    }
    return QSqlDatabase::database(connName);
}

int LinkSQL::selectuser(QString username, QString password)
{
    QSqlQuery q(sql);
    q.prepare("select id,password from users where username=?;");
    q.addBindValue(username);
    q.exec();
    if(q.next()){
        int userid=q.value(0).toInt();
        QString spassword=q.value(1).toString();
        if(spassword==password){
            return userid;
        }
    }
    return 0;
}



QString LinkSQL::selecticon(int id)
{
    QSqlQuery q(sql);
    q.prepare("select path from users where id=?;");
    q.addBindValue(id);
    q.exec();
    if(q.next()){
        return q.value(0).toString();
    }
    return "";
}

int LinkSQL::insertuser(QString name, QString password)
{
    // 注册前先检查用户名是否已被占用
    if(usernameExists(name)){
        return 0;
    }
    QSqlQuery q(sql);
    q.prepare("insert into users (username, password) values (?, ?)");
    q.addBindValue(name);
    q.addBindValue(password);

    if (!q.exec()) {
        qCritical() << "Insert failed:" << q.lastError();
        return 0;
    }
    QVariant idVar = q.lastInsertId();
    int newId = idVar.toInt();
    return newId;
}

bool LinkSQL::usernameExists(QString username)
{
    QSqlQuery q(sql);
    q.prepare("select 1 from users where username=? limit 1;");
    q.addBindValue(username);
    q.exec();
    return q.next();
}

/**
 * @brief 更新用户信息（包括用户名和头像）
 * @param id 用户ID
 * @param name 新用户名
 * @param path 头像文件路径（相对于服务器）
 * 
 * 功能：
 * 1. 更新数据库中的用户名和头像路径
 * 2. 记录操作日志
 */
void LinkSQL::updateinformation(int id, QString name, QString path)
{
    QSqlQuery q(sql);
    
    // 准备SQL更新语句
    q.prepare("update users set username=?,path=? where id=?");
    q.addBindValue(name);
    q.addBindValue(path);
    q.addBindValue(id);
    
    // 执行更新
    bool success = q.exec();
    
    // 记录操作结果
    if(success){
        qDebug() << "✅ 数据库更新成功 - 用户ID:" << id << "用户名:" << name << "头像路径:" << path;
    }else{
        qDebug() << "❌ 数据库更新失败:" << q.lastError().text();
    }
}

/**
 * @brief 仅更新用户名（不更新头像）
 * @param id 用户ID
 * @param name 新用户名
 */
void LinkSQL::updatenameonly(int id, QString name)
{
    QSqlQuery q(sql);
    
    // 准备SQL更新语句
    q.prepare("update users set username=? where id=?");
    q.addBindValue(name);
    q.addBindValue(id);
    
    // 执行更新
    bool success = q.exec();
    
    // 记录操作结果
    if(success){
        qDebug() << "✅ 用户名更新成功 - 用户ID:" << id << "新用户名:" << name;
    }else{
        qDebug() << "❌ 用户名更新失败:" << q.lastError().text();
    }
}



int LinkSQL::selectuserbyname(QString username)
{
    QSqlQuery q(sql);
    q.prepare("select id from users where username=?;");
    q.addBindValue(username);
    q.exec();
    if(q.next()){
        return q.value(0).toInt();
    }
    return 0;
}

QString LinkSQL::selectname(int id)
{
    QSqlQuery q(sql);
    q.prepare("select username from users where id=?;");
    q.addBindValue(id);
    q.exec();
    if(q.next()){
        return q.value(0).toString();
    }
    return "";
}



void LinkSQL::selectfriend(int id)
{
    QSqlQuery q(sql);
    q.prepare("select friendid from friendships where userid=?");
    q.addBindValue(id);
    q.exec();
    int total=q.size();
    int cur=0;
    while(q.next()){
        cur++;
        int friendid=q.value(0).toInt();
        qDebug()<<"id:1"<<friendid<<'\n';
        emit frienddata(friendid);
        if(cur==total){
            emit friendok();
        }
    }
}



void LinkSQL::addfriend(int userid, int friendid)
{
    QSqlQuery q(sql);
    q.prepare("insert into friendships(userid,friendid) value (?,?);");
    q.addBindValue(userid);
    q.addBindValue(friendid);
    q.exec();
    q.prepare("insert into friendships(userid,friendid) value (?,?);");
    q.addBindValue(friendid);
    q.addBindValue(userid);
    q.exec();
}

void LinkSQL::insertgroupchat(int id)
{
    QSqlQuery q(sql);
    q.prepare("insert into groupchat(id) value (?);");
    q.addBindValue(id);
    q.exec();
    QString tablename="";
    int p=id;
    while(p){
        char a='a'+(p%10);
        tablename+=a;
        p/=10;
    }
    q.prepare(QString("CREATE TABLE IF NOT EXISTS %1("
                      "id int not null"
                      ");").arg(tablename));
    q.exec();
    emit createtableok();
}

void LinkSQL::addmember(QList<int> list,int id)
{
    QSqlQuery q(sql);
    QString tablename="";
    int p=id;
    while(p){
        char a='a'+(p%10);
        tablename+=a;
        p/=10;
    }
    for(int i=0;i<list.count();i++){
        q.prepare("insert into friendships(userid,friendid) value (?,?);");
        q.addBindValue(list[i]);
        q.addBindValue(id);
        q.exec();
        q.prepare(QString("insert into %1(id) value (?);").arg(tablename));
        q.addBindValue(list[i]);
        q.exec();
    }
}

bool LinkSQL::isgroupchat(int id)
{
    QSqlQuery q(sql);
    q.prepare("select *from groupchat;");
    q.exec();
    while(q.next()){
        int groupchatid=q.value(0).toInt();
        if(groupchatid==id){
            return 1;
        }
    }
    return 0;
}

void LinkSQL::selectgroupmembers(int groupchatid)
{
    QString s="";
    int p=groupchatid;
    while(p){
        char a='a'+(p%10);
        s+=a;
        p=p/10;
    }
    QSqlQuery q(sql);
    q.prepare(QString("select *from %1").arg(s));
    q.exec();
    while(q.next()){
        int id=q.value(0).toInt();
        emit groupmembersid(groupchatid,id);
        // QString pp=selecticon(id);
        // QString name=selectname(id);
        // if(pp.isEmpty()){
        //     emit groupmembersid(groupchatid,id,0,name);
        // }else{
        //     emit groupmembersid(groupchatid,id,1,name);
        // }
    }
}

int LinkSQL::friendcount(int id)
{
    QSqlQuery q(sql);
    q.prepare("select friendid from friendships where userid=?");
    q.addBindValue(id);
    q.exec();
    return q.size();
}


// 朋友圈相关实现

/**
 * @brief 插入新动态到数据库
 * @param userId 发布者用户ID
 * @param content 动态内容
 * @param imageCount 图片数量
 * @return 新插入的动态ID，失败返回0
 * 
 * 执行SQL INSERT操作，将动态数据插入moments表
 */
int LinkSQL::insertMoment(int userId, QString content, int imageCount)
{
    QSqlQuery q(sql);
    q.prepare("INSERT INTO moments (user_id, content, image_count) VALUES (?, ?, ?)");
    q.addBindValue(userId);
    q.addBindValue(content);
    q.addBindValue(imageCount);
    
    if (!q.exec()) {
        qCritical() << "Insert moment failed:" << q.lastError();
        return 0;
    }
    return q.lastInsertId().toInt();
}

/**
 * @brief 获取用户自己的动态列表
 * @param userId 用户ID
 * @param page 页码（从1开始）
 * @param pageSize 每页数量
 * 
 * 查询用户自己发布的动态，按时间倒序排列
 * 通过momentData信号发送每条动态的详细信息
 */
void LinkSQL::getMomentList(int userId, int page, int pageSize)
{
    QSqlQuery q(sql);
    int offset = (page - 1) * pageSize;
    
    // 获取用户自己的动态
    q.prepare("SELECT m.id, m.user_id, u.username, u.path, m.content, m.image_count, "
              "m.created_at, "
              "(SELECT COUNT(*) FROM moment_likes WHERE moment_id = m.id) as like_count, "
              "(SELECT COUNT(*) FROM moment_comments WHERE moment_id = m.id) as comment_count, "
              "(SELECT COUNT(*) FROM moment_likes WHERE moment_id = m.id AND user_id = ?) as is_liked "
              "FROM moments m "
              "JOIN users u ON m.user_id = u.id "
              "WHERE m.user_id = ? "
              "ORDER BY m.created_at DESC "
              "LIMIT ? OFFSET ?");
    q.addBindValue(userId);
    q.addBindValue(userId);
    q.addBindValue(pageSize);
    q.addBindValue(offset);
    
    if (!q.exec()) {
        qCritical() << "Get moment list failed:" << q.lastError();
        return;
    }
    
    while (q.next()) {
        int momentId = q.value(0).toInt();
        int authorId = q.value(1).toInt();
        QString username = q.value(2).toString();
        QString userIcon = q.value(3).toString();
        QString content = q.value(4).toString();
        int imageCount = q.value(5).toInt();
        QString createdAt = q.value(6).toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        int likeCount = q.value(7).toInt();
        int commentCount = q.value(8).toInt();
        bool isLiked = q.value(9).toInt() > 0;
        
        emit momentData(momentId, authorId, username, userIcon, content, 
                       imageCount, likeCount, commentCount, createdAt, isLiked);
    }
}

/**
 * @brief 获取好友动态列表（包括自己）
 * @param userId 用户ID
 * @param page 页码（从1开始）
 * @param pageSize 每页数量
 * 
 * 查询用户所有好友的动态（包括自己），按时间倒序排列
 * 使用JOIN查询关联用户信息和点赞/评论统计
 * 通过momentData信号发送每条动态的详细信息
 */
void LinkSQL::getFriendMoments(int userId, int page, int pageSize)
{
    QSqlQuery q(sql);
    int offset = (page - 1) * pageSize;
    
    // 获取好友的动态（包括自己）
    q.prepare("SELECT m.id, m.user_id, u.username, u.path, m.content, m.image_count, "
              "m.created_at, "
              "(SELECT COUNT(*) FROM moment_likes WHERE moment_id = m.id) as like_count, "
              "(SELECT COUNT(*) FROM moment_comments WHERE moment_id = m.id) as comment_count, "
              "(SELECT COUNT(*) FROM moment_likes WHERE moment_id = m.id AND user_id = ?) as is_liked "
              "FROM moments m "
              "JOIN users u ON m.user_id = u.id "
              "WHERE m.user_id IN (SELECT friendid FROM friendships WHERE userid = ?) "
              "OR m.user_id = ? "
              "ORDER BY m.created_at DESC "
              "LIMIT ? OFFSET ?");
    q.addBindValue(userId);
    q.addBindValue(userId);
    q.addBindValue(userId);
    q.addBindValue(pageSize);
    q.addBindValue(offset);
    
    if (!q.exec()) {
        qCritical() << "Get friend moments failed:" << q.lastError();
        return;
    }
    
    while (q.next()) {
        int momentId = q.value(0).toInt();
        int authorId = q.value(1).toInt();
        QString username = q.value(2).toString();
        QString userIcon = q.value(3).toString();
        QString content = q.value(4).toString();
        int imageCount = q.value(5).toInt();
        QString createdAt = q.value(6).toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        int likeCount = q.value(7).toInt();
        int commentCount = q.value(8).toInt();
        bool isLiked = q.value(9).toInt() > 0;
        
        emit momentData(momentId, authorId, username, userIcon, content, 
                       imageCount, likeCount, commentCount, createdAt, isLiked);
    }
}

/**
 * @brief 删除动态
 * @param momentId 动态ID
 * @param userId 用户ID
 * @return 删除成功返回true，失败返回false
 * 
 * 只能删除自己发布的动态，通过WHERE条件限制
 */
bool LinkSQL::deleteMoment(int momentId, int userId)
{
    QSqlQuery q(sql);
    // 只能删除自己的动态
    q.prepare("DELETE FROM moments WHERE id = ? AND user_id = ?");
    q.addBindValue(momentId);
    q.addBindValue(userId);
    
    if (!q.exec()) {
        qCritical() << "Delete moment failed:" << q.lastError();
        return false;
    }
    return q.numRowsAffected() > 0;
}

/**
 * @brief 点赞动态
 * @param momentId 动态ID
 * @param userId 用户ID
 * @return 点赞成功返回true，失败返回false
 * 
 * 在moment_likes表中插入点赞记录
 */
bool LinkSQL::likeMoment(int momentId, int userId)
{
    QSqlQuery q(sql);
    q.prepare("INSERT INTO moment_likes (moment_id, user_id) VALUES (?, ?)");
    q.addBindValue(momentId);
    q.addBindValue(userId);
    
    if (!q.exec()) {
        qCritical() << "Like moment failed:" << q.lastError();
        return false;
    }
    return true;
}

/**
 * @brief 取消点赞
 * @param momentId 动态ID
 * @param userId 用户ID
 * @return 取消成功返回true，失败返回false
 * 
 * 从moment_likes表中删除点赞记录
 */
bool LinkSQL::unlikeMoment(int momentId, int userId)
{
    QSqlQuery q(sql);
    q.prepare("DELETE FROM moment_likes WHERE moment_id = ? AND user_id = ?");
    q.addBindValue(momentId);
    q.addBindValue(userId);
    
    if (!q.exec()) {
        qCritical() << "Unlike moment failed:" << q.lastError();
        return false;
    }
    return q.numRowsAffected() > 0;
}

/**
 * @brief 检查用户是否已点赞
 * @param momentId 动态ID
 * @param userId 用户ID
 * @return 已点赞返回true，未点赞返回false
 */
bool LinkSQL::isLiked(int momentId, int userId)
{
    QSqlQuery q(sql);
    q.prepare("SELECT 1 FROM moment_likes WHERE moment_id = ? AND user_id = ? LIMIT 1");
    q.addBindValue(momentId);
    q.addBindValue(userId);
    q.exec();
    return q.next();
}

/**
 * @brief 获取动态的点赞数
 * @param momentId 动态ID
 * @return 点赞数量
 */
int LinkSQL::getLikeCount(int momentId)
{
    QSqlQuery q(sql);
    q.prepare("SELECT COUNT(*) FROM moment_likes WHERE moment_id = ?");
    q.addBindValue(momentId);
    q.exec();
    if (q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}

/**
 * @brief 插入评论到数据库
 * @param momentId 动态ID
 * @param userId 评论者用户ID
 * @param content 评论内容
 * @param replyToUserId 回复的用户ID（0表示不是回复）
 * @return 新插入的评论ID，失败返回0
 * 
 * 支持普通评论和回复评论两种模式
 */
int LinkSQL::insertComment(int momentId, int userId, QString content, int replyToUserId)
{
    QSqlQuery q(sql);
    if (replyToUserId > 0) {
        q.prepare("INSERT INTO moment_comments (moment_id, user_id, content, reply_to_user_id) "
                  "VALUES (?, ?, ?, ?)");
        q.addBindValue(momentId);
        q.addBindValue(userId);
        q.addBindValue(content);
        q.addBindValue(replyToUserId);
    } else {
        q.prepare("INSERT INTO moment_comments (moment_id, user_id, content) VALUES (?, ?, ?)");
        q.addBindValue(momentId);
        q.addBindValue(userId);
        q.addBindValue(content);
    }
    
    if (!q.exec()) {
        qCritical() << "Insert comment failed:" << q.lastError();
        return 0;
    }
    return q.lastInsertId().toInt();
}

/**
 * @brief 删除评论
 * @param commentId 评论ID
 * @param userId 用户ID
 * @param momentId 动态ID
 * @return 删除成功返回true，失败返回false
 * 
 * 可以删除自己的评论，或者删除自己动态下的任何评论
 */
bool LinkSQL::deleteComment(int commentId, int userId, int momentId)
{
    QSqlQuery q(sql);
    // 可以删除自己的评论，或者删除自己动态下的任何评论
    q.prepare("DELETE FROM moment_comments WHERE id = ? AND "
              "(user_id = ? OR moment_id IN (SELECT id FROM moments WHERE id = ? AND user_id = ?))");
    q.addBindValue(commentId);
    q.addBindValue(userId);
    q.addBindValue(momentId);
    q.addBindValue(userId);
    
    if (!q.exec()) {
        qCritical() << "Delete comment failed:" << q.lastError();
        return false;
    }
    return q.numRowsAffected() > 0;
}

/**
 * @brief 获取动态的评论列表
 * @param momentId 动态ID
 * 
 * 查询指定动态的所有评论，按时间升序排列
 * 通过commentData信号发送每条评论的详细信息
 */
void LinkSQL::getComments(int momentId)
{
    QSqlQuery q(sql);
    q.prepare("SELECT c.id, c.user_id, u.username, c.content, c.reply_to_user_id, "
              "(SELECT username FROM users WHERE id = c.reply_to_user_id) as reply_to_username, "
              "c.created_at "
              "FROM moment_comments c "
              "JOIN users u ON c.user_id = u.id "
              "WHERE c.moment_id = ? "
              "ORDER BY c.created_at ASC");
    q.addBindValue(momentId);
    
    if (!q.exec()) {
        qCritical() << "Get comments failed:" << q.lastError();
        return;
    }
    
    while (q.next()) {
        int commentId = q.value(0).toInt();
        int userId = q.value(1).toInt();
        QString username = q.value(2).toString();
        QString content = q.value(3).toString();
        int replyToUserId = q.value(4).toInt();
        QString replyToUsername = q.value(5).toString();
        QString createdAt = q.value(6).toDateTime().toString("yyyy-MM-dd HH:mm:ss");
        
        emit commentData(commentId, userId, username, content, 
                        replyToUserId, replyToUsername, createdAt);
    }
}

/**
 * @brief 获取动态的评论数
 * @param momentId 动态ID
 * @return 评论数量
 */
int LinkSQL::getCommentCount(int momentId)
{
    QSqlQuery q(sql);
    q.prepare("SELECT COUNT(*) FROM moment_comments WHERE moment_id = ?");
    q.addBindValue(momentId);
    q.exec();
    if (q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}

// 朋友圈图片相关实现

/**
 * @brief 插入图片记录到数据库
 * @param momentId 动态ID
 * @param imagePath 图片存储路径
 * @param order 图片顺序
 * @param width 图片宽度
 * @param height 图片高度
 * @param fileSize 文件大小
 * @return 新插入的图片ID，失败返回0
 */
int LinkSQL::insertMomentImage(int momentId, QString imagePath, int order,
                               int width, int height, int fileSize)
{
    QSqlQuery q(sql);
    q.prepare("INSERT INTO moment_images (moment_id, image_path, image_order, "
              "width, height, file_size) VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(momentId);
    q.addBindValue(imagePath);
    q.addBindValue(order);
    q.addBindValue(width);
    q.addBindValue(height);
    q.addBindValue(fileSize);
    
    if (!q.exec()) {
        qCritical() << "Insert moment image failed:" << q.lastError();
        return 0;
    }
    return q.lastInsertId().toInt();
}

/**
 * @brief 获取动态的图片列表
 * @param momentId 动态ID
 * 
 * 查询指定动态的所有图片，按顺序排列
 * 通过momentImageData信号发送每张图片的信息
 */
void LinkSQL::getMomentImages(int momentId)
{
    QSqlQuery q(sql);
    q.prepare("SELECT id, image_path, image_order, width, height "
              "FROM moment_images WHERE moment_id = ? ORDER BY image_order ASC");
    q.addBindValue(momentId);
    
    if (!q.exec()) {
        qCritical() << "Get moment images failed:" << q.lastError();
        return;
    }
    
    while (q.next()) {
        int imageId = q.value(0).toInt();
        QString imagePath = q.value(1).toString();
        int order = q.value(2).toInt();
        int width = q.value(3).toInt();
        int height = q.value(4).toInt();
        
        emit momentImageData(imageId, momentId, imagePath, order, width, height);
    }
}

/**
 * @brief 删除动态的所有图片记录
 * @param momentId 动态ID
 * @return 删除成功返回true
 * 
 * 注意：这只删除数据库记录，不删除实际文件
 * 实际文件应该在删除动态时一并删除
 */
bool LinkSQL::deleteMomentImages(int momentId)
{
    QSqlQuery q(sql);
    q.prepare("DELETE FROM moment_images WHERE moment_id = ?");
    q.addBindValue(momentId);
    
    if (!q.exec()) {
        qCritical() << "Delete moment images failed:" << q.lastError();
        return false;
    }
    return true;
}
