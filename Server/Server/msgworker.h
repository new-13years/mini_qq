/**
 * @file msgworker.h
 * @brief 消息处理工作线程类定义
 * @details 负责处理客户端的消息通信，包括登录、注册、好友管理、群聊等功能
 */

#ifndef MSGWORKER_H
#define MSGWORKER_H

#include <QObject>
#include<QThread>
#include<QTcpSocket>
#include "baseworker.h"
#include "linksql.h"

/**
 * @class MsgWorker
 * @brief 消息处理工作线程
 * @details 继承自QThread和BaseWorker，处理客户端的所有消息通信
 *          支持的功能包括：
 *          - 用户登录、注册
 *          - 好友添加、删除、查询
 *          - 群聊创建、管理
 *          - 消息发送、接收
 *          - 在线状态管理
 *          - 离线消息处理
 */
class MsgWorker : public QThread,BaseWorker
{
    Q_OBJECT
    
private:
    QTcpSocket *msgsocket;      // 消息Socket指针
    qintptr m_sock;             // Socket描述符
    LinkSQL *sql;               // 数据库操作对象指针

public:
    /**
     * @brief 构造函数
     * @param sock Socket描述符
     * @param parent 父对象指针
     */
    explicit MsgWorker(qintptr sock,QObject *parent = nullptr);

    /**
     * @brief 断开连接
     * @details 重写BaseWorker的虚函数，断开消息Socket连接
     */
    void disconnect()override;

    /**
     * @brief 析构函数
     * @details 清理Socket和数据库资源
     */
    ~MsgWorker();

protected:
    /**
     * @brief 线程运行函数
     * @details 重写QThread的run函数，初始化Socket并启动事件循环
     */
    void run()override;

private:
    /**
     * @brief 管理JSON消息
     * @param data JSON数据
     * @param msgtcp 消息Socket指针
     * @details 解析JSON消息并根据type字段分发到不同的处理函数
     */
    void managejson(QByteArray data,QTcpSocket *msgtcp);
    
    /**
     * @brief 打包文件数据并发送
     * @param chunk 文件数据块
     * @param fileid 文件ID
     * @param mark Socket标识
     * @param toid 目标用户ID
     */
    void packingfile(const QByteArray &chunk, qint64 fileid, QString mark,int toid);
    
    /**
     * @brief 添加文件传输任务到队列
     * @param queue 文件传输队列
     * @param fileid 文件ID
     * @param type 文件类型
     * @param size 文件大小
     * @param id 用户ID
     */
    void addfilequeue(QQueue<FileTransferContext> *queue, qint64 fileid,QString type,qint64 size,int id);
    
    /**
     * @brief 添加好友
     * @param type 消息类型
     * @param mark Socket标识
     * @param userid 用户ID
     * @param friendid 好友ID
     * @param friendname 好友名称
     * @param isgroupchat 是否为群聊
     * @param allsize 总数量
     * @param cursize 当前数量
     */
    void addfriend(QString type,QString mark,int userid,int friendid,QString friendname,bool isgroupchat,int allsize=0,int cursize=0);
    
    /**
     * @brief 在线发送消息
     * @param id 用户ID
     * @details 发送用户的所有离线消息
     */
    void onlinesendmsg(int id);
    
    /**
     * @brief 发送在线消息
     * @param id 用户ID
     * @param data 消息数据
     */
    void sendonlinemsg(int id,QByteArray &data);
    
    /**
     * @brief 发送群聊信息
     * @param list 群成员ID列表
     * @param chatname 群聊名称
     * @param groupchatid 群聊ID
     * @details 处理新建的群聊，通知所有成员
     */
    void sendgroupchat(QList<int> &list, QString chatname,int groupchatid);
    
    /**
     * @brief 初始化群聊
     * @param myid 当前用户ID
     * @param groupchatid 群聊ID
     * @param groupmemberid 群成员ID
     * @param path 路径标识
     * @param groupmembername 群成员名称
     */
    void initgroupchat(int myid,int groupchatid,int groupmemberid,bool path,QString groupmembername);
    
    /**
     * @brief 发送群聊标识
     * @param list 群成员ID列表
     * @param mark 群聊标识
     */
    void sendgroupmark(QList<int> list, QString mark);
    
    /**
     * @brief 在群组中发送消息
     * @param groupchatid 群聊ID
     * @param sender 发送者ID
     * @param msg 消息内容
     * @param id 接收者ID
     */
    void sendmsgingroup(int groupchatid, int sender, QString msg, int id);

private slots:
    /**
     * @brief 消息数据读取槽函数
     * @param msgtcp 消息Socket指针
     * @details 处理消息Socket接收到的数据
     */
    void msgreaddata(QTcpSocket *msgtcp);

public slots:
    /**
     * @brief 其他线程发送消息槽函数
     * @param header 消息头数据
     * @details 重写BaseWorker的虚函数，处理其他线程发来的消息请求
     */
    void otherthreadsendmsg(QByteArray header)override;

public:
signals:
    /**
     * @brief 删除线程信号
     */
    void deletethread();
    
    /**
     * @brief 发送数据信号
     * @param data 要发送的数据
     */
    void senddatasignal(QByteArray data)override;
    
    /**
     * @brief 删除群组数据信号
     */
    void deletegroupdata();
};

#endif // MSGWORKER_H
