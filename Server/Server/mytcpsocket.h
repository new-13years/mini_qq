/**
 * @file mytcpsocket.h
 * @brief 自定义TCP Socket类定义
 * @details 继承自QTcpSocket，用于发送新连接的Socket描述符信号（预留功能）
 */

#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H

#include <QObject>
#include<QTcpSocket>

/**
 * @class MyTcpSocket
 * @brief 自定义TCP Socket
 * @details 重写incomingConnection方法，发送新连接信号（当前未使用）
 */
class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
    
public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针
     */
    explicit MyTcpSocket(QObject *parent = nullptr);

protected:
    /**
     * @brief 处理新连接
     * @param socketDescriptor Socket描述符
     * @details 发送newDescriptor信号（预留功能，当前未使用）
     */
    virtual void incomingConnection(qintptr socketDescriptor);

signals:
    /**
     * @brief 新连接描述符信号
     * @param socket Socket描述符
     */
    void newDescriptor(qintptr socket);
};

#endif // MYTCPSOCKET_H
