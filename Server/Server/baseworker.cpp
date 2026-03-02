/**
 * @file baseworker.cpp
 * @brief 工作线程基类实现
 * @details 实现BaseWorker类的静态成员变量初始化
 */

#include "baseworker.h"

// ========== 静态成员变量初始化 ==========
QMap<QString,A> BaseWorker::socketmap;                          // socket标识到Worker对象的映射
QMap<int,QQueue<FileTransferContext>*>BaseWorker::queuemap;     // 用户ID到文件传输队列的映射
QMap<int,QMutex*>BaseWorker::mutexmap;                          // 用户ID到文件传输互斥锁的映射
QMap<int,QString>BaseWorker::idmarkmap;                         // 用户ID到socket标识的映射
QMutex BaseWorker::mutexmutex;                                  // 保护mutexmap的互斥锁
QMutex BaseWorker::idmarkmutex;                                 // 保护idmarkmap的互斥锁
QMutex BaseWorker::socketmapmutex;                              // 保护socketmap的互斥锁
QMutex BaseWorker::queuemapmutex;                               // 保护queuemap的互斥锁
qint64 BaseWorker::m_fileid=0;                                  // 全局文件传输ID计数器，初始值为0
QMutex BaseWorker::fileidmutex;                                 // 保护文件ID的互斥锁
QMap<int,B*>BaseWorker::offlinemsgmap;                          // 用户ID到离线消息队列的映射
QMap<int,bool>BaseWorker::vismap;                               // 用户ID到在线状态的映射
QMutex BaseWorker::vismapmutex;                                 // 保护在线状态映射的互斥锁
QMutex BaseWorker::offlinemsgmapmutex;                          // 保护离线消息映射的互斥锁

/**
 * @brief BaseWorker构造函数
 * @details 默认构造函数，无特殊初始化操作
 */
BaseWorker::BaseWorker()
{

}


