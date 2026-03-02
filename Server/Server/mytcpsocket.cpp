/**
 * @file mytcpsocket.cpp
 * @brief 自定义TCP Socket实现
 */

#include "mytcpsocket.h"

/**
 * @brief 构造函数
 * @param parent 父对象指针
 */
MyTcpSocket::MyTcpSocket(QObject *parent)
    : QTcpSocket{parent}
{

}

/**
 * @brief 处理新连接
 * @param socketDescriptor Socket描述符
 * @details 发送newDescriptor信号（预留功能，当前未使用）
 */
void MyTcpSocket::incomingConnection(qintptr socketDescriptor)
{
    emit newDescriptor(socketDescriptor);
}
