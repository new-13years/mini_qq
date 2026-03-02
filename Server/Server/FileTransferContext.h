/**
 * @file FileTransferContext.h
 * @brief 文件传输上下文类定义
 * @details 用于跟踪文件传输的状态和数据
 */

#ifndef FILETRANSFERCONTEXT_H
#define FILETRANSFERCONTEXT_H
#include<QString>

/**
 * @class FileTransferContext
 * @brief 文件传输上下文
 * @details 存储文件传输过程中的所有相关信息，包括文件ID、类型、大小和数据
 *          用于管理分块传输的文件接收状态
 */
class FileTransferContext{
public:
    QString type;           // 文件类型（如"updateinformation"表示头像更新）
    qint64 fileId;          // 文件唯一标识ID
    qint64 totalSize;       // 文件总大小（字节）
    qint64 receivedSize;    // 当前已接收大小（字节）
    QByteArray data;        // 文件内容数据

    /**
     * @brief 相等运算符重载
     * @param other 另一个FileTransferContext对象
     * @return 如果两个对象的fileId相同则返回true
     * @details 用于在队列中查找和比较文件传输任务
     */
    bool operator==(const FileTransferContext &other)const{
        return this->fileId==other.fileId;
    }
};

#endif // FILETRANSFERCONTEXT_H
