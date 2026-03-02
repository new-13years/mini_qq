/**
 * @file baseworker.h
 * @brief 工作线程基类定义
 * @details 定义了消息处理和文件传输的基础工作类，提供线程间通信和资源管理功能
 */

#ifndef BASEWORKER_H
#define BASEWORKER_H

#include<QObject>
#include<QMap>
#include<QMutex>
#include<QTcpSocket>
#include<QQueue>
#include<FileTransferContext.h>
#include<QMetaObject>

class BaseWorker;

/**
 * @struct A
 * @brief Worker对象容器结构
 * @details 用于存储每个连接对应的消息处理worker和文件传输worker
 */
struct A{
    BaseWorker *msgworker=NULL;     // 消息处理worker指针
    BaseWorker *fileworker=NULL;    // 文件传输worker指针
};

/**
 * @struct B
 * @brief 离线消息队列结构
 * @details 用于存储用户的离线消息，包含消息队列和对应的互斥锁
 */
struct B{
    QMutex *mutex=NULL;                 // 队列访问互斥锁
    QQueue<QByteArray>* queue=NULL;     // 离线消息队列

    /**
     * @brief 构造函数
     * @details 初始化消息队列和互斥锁
     */
    B(){
        queue=new QQueue<QByteArray>;
        mutex=new QMutex;
    }
    
    /**
     * @brief 析构函数
     * @details 释放消息队列和互斥锁资源
     */
    ~B(){
        delete mutex;
        mutex=NULL;
        delete queue;
        queue=NULL;
    }
};
/**
 * @class BaseWorker
 * @brief 工作线程基类
 * @details 所有worker类的抽象基类，提供消息处理、文件传输等基础功能
 *          管理全局的socket映射、文件传输队列、离线消息等共享资源
 */
class BaseWorker
{
private:
    //QTcpSocket *m_socket=NULL;  // 预留的socket指针（未使用）
    
public:
    // ========== 全局静态资源映射表 ==========
    static QMap<QString,A>socketmap;                            // socket标识 -> Worker对象映射
    static QMap<int,QQueue<FileTransferContext>*>queuemap;      // 用户ID -> 文件传输队列映射
    static QMap<int,QMutex*>mutexmap;                           // 用户ID -> 文件传输互斥锁映射
    static QMap<int,QString>idmarkmap;                          // 用户ID -> socket标识映射
    
    // ========== 全局互斥锁 ==========
    static QMutex mutexmutex;           // 保护mutexmap的互斥锁
    static QMutex idmarkmutex;          // 保护idmarkmap的互斥锁
    static QMutex socketmapmutex;       // 保护socketmap的互斥锁
    static QMutex queuemapmutex;        // 保护queuemap的互斥锁
    static QMutex fileidmutex;          // 保护文件ID的互斥锁
    static QMutex vismapmutex;          // 保护在线状态映射的互斥锁
    static QMutex offlinemsgmapmutex;   // 保护离线消息映射的互斥锁
    
    // ========== 全局共享数据 ==========
    static qint64 m_fileid;                     // 全局文件传输ID计数器
    static QMap<int,B*>offlinemsgmap;           // 用户ID -> 离线消息队列映射
    static QMap<int,bool>vismap;                // 用户ID -> 在线状态映射
    
public:
    /**
     * @brief 构造函数
     */
    explicit BaseWorker();

    /**
     * @brief 断开连接（纯虚函数）
     * @details 子类必须实现此函数，用于清理连接资源
     */
    virtual void disconnect()=0;

public slots:
    /**
     * @brief 其他线程发送消息槽函数（纯虚函数）
     * @param header 消息头数据
     * @details 用于接收其他线程发送的消息请求
     */
    virtual void otherthreadsendmsg(QByteArray header)=0;
    
signals:
    /**
     * @brief 写入文件socket请求信号
     * @param data 要发送的数据
     * @param mark socket标识
     * @details 用于请求向指定的文件传输socket写入数据
     */
    void writeFileSocketRequest(QByteArray data, QString mark);

    /**
     * @brief 发送数据信号（纯虚函数）
     * @param data 要发送的数据
     * @details 子类必须实现此信号，用于发送数据到客户端
     */
    virtual void senddatasignal(QByteArray data)=0;
};

#endif // BASEWORKER_H
