/**
 * @file fileworker.h
 * @brief 文件传输工作线程类定义（旧版本）
 * @details 负责处理文件传输相关的Socket通信，功能类似FileSocketWorker
 *          这是一个较早的实现版本
 */

#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include<QThread>
#include<QTcpSocket>
#include "baseworker.h"
#include<QTimer>

/**
 * @class FileWorker
 * @brief 文件传输工作线程（旧版本）
 * @details 继承自QThread和BaseWorker，处理文件传输相关的网络通信
 *          支持文件接收、转发、群组文件分发等功能
 */
class FileWorker : public QThread,BaseWorker
{
    Q_OBJECT
    
public:
    /**
     * @brief 构造函数
     * @param sock Socket描述符
     * @param parent 父对象指针
     */
    explicit FileWorker(qintptr sock,QObject *parent = nullptr);

    /**
     * @brief 断开连接
     * @details 重写BaseWorker的虚函数，断开文件传输Socket连接
     */
    void disconnect()override;

    /**
     * @brief 析构函数
     * @details 清理Socket资源
     */
    ~FileWorker();

protected:
    /**
     * @brief 线程运行函数
     * @details 重写QThread的run函数，初始化Socket并启动事件循环
     */
    void run()override;

private:
    /**
     * @brief 打包文件数据并发送
     * @param chunk 文件数据块
     * @param fileid 文件ID
     * @param mark Socket标识
     * @param toid 目标用户ID
     * @details 将文件数据打包成协议格式并发送，如果目标用户离线则加入离线消息队列
     */
    void packingfile(const QByteArray &chunk, qint64 fileid, QString mark,int toid);
    
    /**
     * @brief 发送图片数据
     * @param id 目标用户ID
     * @param fileid 文件ID
     * @param data 图片数据
     * @details 向指定用户发送图片文件数据
     */
    void sendpix(int id, qint64 fileid, QByteArray data);

private:
    QTcpSocket *filesocket=NULL;    // 文件传输Socket指针
    qintptr m_sock;                 // Socket描述符
    QTimer *timer;                  // 定时器（预留）

private slots:
    /**
     * @brief 文件数据读取槽函数
     * @param filetcp 文件传输Socket指针
     * @details 处理文件Socket的数据接收，支持多种传输模式
     */
    void filereaddata(QTcpSocket *filetcp);

public slots:
    /**
     * @brief 其他线程发送消息槽函数
     * @param header 消息头数据
     * @details 重写BaseWorker的虚函数，处理其他线程发来的消息请求
     */
    void otherthreadsendmsg( QByteArray header)override;

public:
signals:
    /**
     * @brief 删除线程信号
     * @details 当线程需要被删除时发出此信号
     */
    void deletethread();
    
    /**
     * @brief 发送数据信号
     * @param data 要发送的数据
     * @details 重写BaseWorker的虚函数，用于发送数据到客户端
     */
    void senddatasignal(QByteArray data)override;
};

#endif // FILEWORKER_H
