/**
 * @file imagehelper.h
 * @brief 服务器端图片处理辅助类
 * @details 提供图片保存和处理的辅助方法
 */

#ifndef IMAGEHELPER_H
#define IMAGEHELPER_H

#include <QImage>
#include <QByteArray>
#include <QBuffer>
#include <QDebug>
#include <QFile>
#include <QDir>

/**
 * @class ImageHelper
 * @brief 服务器端图片处理辅助类
 * 
 * 功能：
 * 1. 安全保存图片（自动清理iCCP）
 * 2. 自动检测图片格式
 * 3. 统一转换为JPEG格式
 */
class ImageHelper
{
public:
    /**
     * @brief 安全保存图片（自动清理iCCP，兼容Windows 11）
     * @param imageData 原始图片数据
     * @param filePath 保存路径（不含扩展名）
     * @param userId 用户ID（用于日志）
     * @return 实际保存的文件路径（含扩展名）
     * 
     * 功能：
     * 1. 加载图片数据
     * 2. 重新保存为JPEG格式（自动清理iCCP）
     * 3. 删除旧格式的文件
     * 4. 返回实际保存的文件路径
     */
    static QString saveImageSafely(const QByteArray &imageData, const QString &filePath, int userId)
    {
        // 加载图片
        QImage img;
        if (!img.loadFromData(imageData)) {
            qDebug() << "❌ ImageHelper: 无法加载图片数据，用户ID:" << userId;
            return QString();
        }
        
        qDebug() << "✅ ImageHelper: 图片加载成功，尺寸:" << img.width() << "x" << img.height();
        
        // 确保目录存在
        QFileInfo fileInfo(filePath);
        QDir dir = fileInfo.dir();
        if (!dir.exists()) {
            dir.mkpath(".");
            qDebug() << "📁 ImageHelper: 创建目录:" << dir.path();
        }
        
        // 删除所有可能存在的旧格式文件
        QStringList oldFormats = {"png", "jpg", "jpeg", "gif", "bmp"};
        for (const QString &fmt : oldFormats) {
            QString oldFile = filePath + "." + fmt;
            if (QFile::exists(oldFile)) {
                QFile::remove(oldFile);
                qDebug() << "🗑️  ImageHelper: 删除旧文件:" << oldFile;
            }
        }
        
        // 统一保存为JPEG格式（不会有iCCP问题）
        QString finalPath = filePath + ".jpg";
        
        if (img.save(finalPath, "JPEG", 95)) {
            qint64 fileSize = QFile(finalPath).size();
            qDebug() << "✅ ImageHelper: 图片保存成功:" << finalPath 
                     << "大小:" << fileSize << "字节";
            return finalPath;
        } else {
            qDebug() << "❌ ImageHelper: 图片保存失败:" << finalPath;
            return QString();
        }
    }
    
    /**
     * @brief 检测图片格式
     * @param imageData 图片数据
     * @return 格式名称（PNG/JPEG/GIF/BMP/UNKNOWN）
     */
    static QString detectImageFormat(const QByteArray &imageData)
    {
        if (imageData.size() < 4) {
            return "UNKNOWN";
        }
        
        if (imageData.startsWith("\x89PNG")) {
            return "PNG";
        } else if (imageData.startsWith("\xFF\xD8\xFF")) {
            return "JPEG";
        } else if (imageData.startsWith("GIF8")) {
            return "GIF";
        } else if (imageData.startsWith("BM")) {
            return "BMP";
        }
        
        return "UNKNOWN";
    }
    
    /**
     * @brief 清理并重新编码图片数据
     * @param imageData 原始图片数据
     * @return 清理后的JPEG数据
     */
    static QByteArray cleanAndConvertToJPEG(const QByteArray &imageData)
    {
        QImage img;
        if (!img.loadFromData(imageData)) {
            qDebug() << "❌ ImageHelper: 无法加载图片进行清理";
            return QByteArray();
        }
        
        QByteArray jpegData;
        QBuffer buffer(&jpegData);
        buffer.open(QIODevice::WriteOnly);
        
        if (img.save(&buffer, "JPEG", 95)) {
            qDebug() << "✅ ImageHelper: 图片清理并转换为JPEG成功";
            qDebug() << "   原始大小:" << imageData.size() << "字节";
            qDebug() << "   转换后:" << jpegData.size() << "字节";
            return jpegData;
        }
        
        qDebug() << "❌ ImageHelper: 图片清理失败";
        return QByteArray();
    }
};

#endif // IMAGEHELPER_H
