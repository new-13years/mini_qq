/**
 * @file mytcpserver.h
 * @brief 自定义TCP服务器类定义
 * @details 继承自QTcpServer，用于发送新连接的Socket描述符信号
 */

#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H

#include <QObject>
#include<QTcpServer>

/**
 * @class MyTcpServer
 * @brief 自定义TCP服务器
 * @details 重写incomingConnection方法，将新连接的Socket描述符通过信号发送出去
 *          这样可以在主线程中创建工作线程来处理连接
 */
class MyTcpServer : public QTcpServer
{
    Q_OBJECT
    
public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针
     */
    explicit MyTcpServer(QObject *parent = nullptr);

protected:
    /**
     * @brief 处理新连接
     * @param socketDescriptor Socket描述符
     * @details 重写QTcpServer的虚函数，发送newDescriptor信号而不是直接处理连接
     */
    void incomingConnection(qintptr socketDescriptor);

signals:
    /**
     * @brief 新连接描述符信号
     * @param socket Socket描述符
     * @details 当有新连接时发出此信号，携带Socket描述符
     */
    void newDescriptor(qintptr socket);
};

#endif // MYTCPSERVER_H
