/**
 * @file mainwindow.h
 * @brief 服务器主窗口类定义
 * @details 管理服务器的TCP连接、UDP广播等核心功能
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QTcpServer>
#include<QTcpSocket>
#include<QUdpSocket>
#include<QMutex>
#include<QMap>
#include<QList>
#include<QTimer>
#include<QJsonObject>
#include<QJsonDocument>
#include<QQueue>
#include<FileTransferContext.h>
#include<QThreadPool>
#include "mytcpserver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief 服务器主窗口类
 * @details 负责启动和管理服务器的核心功能：
 *          - 启动消息服务器和文件服务器
 *          - 通过UDP广播服务器地址
 *          - 处理新的客户端连接
 *          - 为每个连接创建独立的工作线程
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     * @details 初始化服务器，启动TCP服务器和UDP广播
     */
    MainWindow(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     * @details 清理UI资源
     */
    ~MainWindow();

private:
    unsigned int port=1210;         // 消息服务器端口号
    MyTcpServer *msgserver=NULL;    // 消息服务器指针
    MyTcpServer *fileserver=NULL;   // 文件服务器指针（端口为port+1）
    QString ip;                     // 服务器IP地址
    QTimer *timer=NULL;             // UDP广播定时器

public slots:
    /**
     * @brief 处理新的消息连接
     * @param socket Socket描述符
     * @details 当有新的消息连接时，创建MsgWorker线程处理
     */
    void do_msgnewConnection(qintptr socket);
    
    /**
     * @brief 处理新的文件连接
     * @param socket Socket描述符
     * @details 当有新的文件连接时，创建FileWorker线程处理
     */
    void do_filenewConnection(qintptr socket);

private:
    Ui::MainWindow *ui;             // UI界面指针
};

#endif // MAINWINDOW_H
