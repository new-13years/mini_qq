/**
 * @file filesocketworker.h
 * @brief 文件传输Socket工作线程类定义
 * @details 负责处理文件传输相关的Socket通信，包括文件接收、转发和分发
 */

#ifndef FILESOCKETWORKER_H
#define FILESOCKETWORKER_H

#include <QObject>
#include <QThread>
#include "baseworker.h"

/**
 * @class FileSocketWorker
 * @brief 文件传输Socket工作线程
 * @details 继承自QThread和BaseWorker，专门处理文件传输相关的网络通信
 *          支持文件接收、转发、群组文件分发等功能
 */
class FileSocketWorker : public QThread,BaseWorker
{
    Q_OBJECT
    
private:
    QTcpSocket *filesocket=NULL;        // 文件传输Socket指针
    qintptr m_socketDescriptor;         // Socket描述符
    
public:
    /**
     * @brief 构造函数
     * @param socketDescriptor Socket描述符
     */
    FileSocketWorker(qintptr socketDescriptor);
    
protected:
    /**
     * @brief 线程运行函数
     * @details 重写QThread的run函数，初始化Socket并启动事件循环
     */
    void run()override;

private:
    /**
     * @brief 打包文件数据
     * @param chunk 文件数据块
     * @param fileid 文件ID
     * @param mark Socket标识
     * @param toid 目标用户ID
     * @details 将文件数据打包成协议格式并发送，如果目标用户离线则加入离线消息队列
     */
    void packingfile(const QByteArray &chunk, qint64 fileid, QString mark,int toid);
    
    /**
     * @brief 打包JSON数据并发送
     * @param json JSON对象
     * @param msgtcp 消息Socket指针
     * @details 将JSON对象序列化并通过Socket发送
     */
    void packintjson(const QJsonObject &json, QTcpSocket *msgtcp);
    
    /**
     * @brief 发送图片数据
     * @param id 目标用户ID
     * @param fileid 文件ID
     * @param data 图片数据
     * @details 向指定用户发送图片文件数据
     */
    void sendpix(int id, qint64 fileid, QByteArray data);

private slots:
    /**
     * @brief 处理写入请求槽函数
     * @param data 要写入的数据
     * @param mark Socket标识
     * @details 处理其他线程发来的写入请求
     */
    void handleWriteRequest(QByteArray data, QString mark);

    /**
     * @brief 文件数据读取槽函数
     * @param filetcp 文件传输Socket指针
     * @details 处理文件Socket的数据接收，支持多种传输模式：
     *          - mark=0: Socket绑定
     *          - mark=1: 文件接收（包括头像更新）
     *          - mark=2: 文件转发
     *          - mark=3: 群组文件分发
     */
    void filereaddata(QTcpSocket *filetcp);
};

#endif // FILESOCKETWORKER_H
