/**
 * @file mytcpserver.cpp
 * @brief 自定义TCP服务器实现
 */

#include "mytcpserver.h"

/**
 * @brief 构造函数
 * @param parent 父对象指针
 */
MyTcpServer::MyTcpServer(QObject *parent)
    : QTcpServer{parent}
{

}

/**
 * @brief 处理新连接
 * @param socketDescriptor Socket描述符
 * @details 当有新连接时，发送newDescriptor信号，将Socket描述符传递给主窗口
 *          主窗口会为每个连接创建独立的工作线程
 */
void MyTcpServer::incomingConnection(qintptr socketDescriptor)
{
    emit newDescriptor(socketDescriptor);
}
