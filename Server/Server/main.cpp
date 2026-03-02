/**
 * @file main.cpp
 * @brief 服务器端程序入口
 * @details 创建Qt应用程序实例并启动主窗口
 */

#include "mainwindow.h"
#include <QApplication>

/**
 * @brief 自定义消息处理器
 * @param type 消息类型
 * @param context 消息上下文
 * @param msg 消息内容
 * 
 * 功能：
 * 1. 过滤libpng的iCCP警告信息
 * 2. 正常输出其他类型的消息
 */
void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);
    
    // 过滤libpng的iCCP警告（PNG颜色配置文件警告）
    if (msg.contains("libpng warning: iCCP")) {
        return;  // 忽略此警告
    }
    
    // 其他消息正常输出
    QByteArray localMsg = msg.toLocal8Bit();
    const char *file = context.file ? context.file : "";
    const char *function = context.function ? context.function : "";
    
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "Debug: %s\n", localMsg.constData());
        break;
    case QtInfoMsg:
        fprintf(stderr, "Info: %s\n", localMsg.constData());
        break;
    case QtWarningMsg:
        fprintf(stderr, "Warning: %s\n", localMsg.constData());
        break;
    case QtCriticalMsg:
        fprintf(stderr, "Critical: %s (%s:%u, %s)\n", 
                localMsg.constData(), file, context.line, function);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s (%s:%u, %s)\n", 
                localMsg.constData(), file, context.line, function);
        abort();
    }
}

/**
 * @brief 主函数
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 程序退出码
 * 
 * 功能：
 * 1. 安装自定义消息处理器（过滤PNG警告）
 * 2. 初始化Qt应用程序
 * 3. 创建并显示服务器主窗口
 * 4. 启动事件循环
 */
int main(int argc, char *argv[])
{
    // 安装自定义消息处理器，过滤PNG颜色配置警告
    qInstallMessageHandler(customMessageHandler);
    
    QApplication a(argc, argv);
    
    MainWindow w;
    w.show();
    
    return a.exec();
}
