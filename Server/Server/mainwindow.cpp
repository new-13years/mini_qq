/**
 * @file mainwindow.cpp
 * @brief 服务器主窗口实现
 * @details 实现服务器的初始化、连接管理和UDP广播功能
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QNetworkInterface>
#include<QMessageBox>
#include<QtEndian>
#include<QDateTime>
#include "fileworker.h"
#include "msgworker.h"
#include"baseworker.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 * @details 初始化服务器的核心功能：
 *          1. 获取服务器在局域网中的IPv4地址
 *          2. 启动消息服务器（端口1210）
 *          3. 启动文件服务器（端口1211）
 *          4. 启动UDP广播定时器，每100ms广播一次服务器信息
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 获取局域网中的IPv4地址
    QList<QHostAddress>addlist=QNetworkInterface::allAddresses();
    foreach (auto &var, addlist) {
        if( var.protocol()==QAbstractSocket::IPv4Protocol){
            // 查找192.168开头的局域网地址
            if(var.toString().startsWith("192.168.")){
                ip=var.toString();
                break;
            }
        }
    }

    // 检查是否成功获取IP地址
    if(ip.isEmpty()){
        QMessageBox::warning(this,"注意","没有提取到服务器在局域网中的IPV4地址");
    }

    // 启动消息服务器
    msgserver=new MyTcpServer(this);
    msgserver->listen(QHostAddress::Any,port);
    connect(msgserver,&MyTcpServer::newDescriptor,this,&MainWindow::do_msgnewConnection);
    
    // 启动文件服务器（端口号为消息服务器端口+1）
    fileserver=new MyTcpServer(this);
    fileserver->listen(QHostAddress::Any,port+1);
    connect(fileserver,&MyTcpServer::newDescriptor,this,&MainWindow::do_filenewConnection);

    // 启动UDP广播定时器
    timer=new QTimer(this);
    connect(timer,&QTimer::timeout,this,[=](){
        // 通过UDP广播服务器IP地址和端口号
        // 格式：SERVER:IP地址:端口号
        QByteArray data=QString("SERVER:%1:%2").arg(ip).arg(msgserver->serverPort()).toUtf8();
        QUdpSocket udpSocket;
        udpSocket.writeDatagram(data, QHostAddress::Broadcast, 45454);
    });
    timer->start(100);  // 每100毫秒广播一次
}

/**
 * @brief 析构函数
 * @details 清理UI资源
 */
MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief 处理新的消息连接
 * @param socket Socket描述符
 * @details 为每个新的消息连接创建独立的MsgWorker线程
 *          线程断开连接后会自动清理资源
 */
void MainWindow::do_msgnewConnection(qintptr socket)
{
    // 创建消息处理工作线程
    MsgWorker *worker=new MsgWorker(socket);
    worker->start();
    
    // 连接线程删除信号，自动清理线程资源
    connect(worker,&MsgWorker::deletethread,this,[worker](){
        worker->exit();
        worker->wait();
        worker->deleteLater();
        qDebug()<<"成功删除文字线程"<<'\n';
    });
}

/**
 * @brief 处理新的文件连接
 * @param socket Socket描述符
 * @details 为每个新的文件连接创建独立的FileWorker线程
 *          线程断开连接后会自动清理资源
 */
void MainWindow::do_filenewConnection(qintptr socket)
{
    // 创建文件传输工作线程
    FileWorker *worker=new FileWorker(socket);
    worker->start();
    
    // 连接线程删除信号，自动清理线程资源
    connect(worker,&FileWorker::deletethread,this,[worker](){
        worker->exit();
        worker->wait();
        worker->deleteLater();
        qDebug()<<"成功删除文件线程"<<'\n';
    });
}
