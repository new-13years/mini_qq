/**
 * @file imagehelper.h
 * @brief 图片加载辅助类
 * @details 提供兼容Windows 11的安全图片加载方法
 */

#ifndef IMAGEHELPER_H
#define IMAGEHELPER_H

#include <QPixmap>
#include <QImage>
#include <QByteArray>
#include <QBuffer>
#include <QDebug>

/**
 * @class ImageHelper
 * @brief 图片处理辅助类
 * 
 * 功能：
 * 1. 安全加载图片（兼容Windows 11）
 * 2. 自动清理PNG的iCCP配置文件
 * 3. 支持多种图片格式
 */
class ImageHelper
{
public:
    /**
     * @brief 安全加载图片（兼容Windows 11）
     * @param imageData 原始图片数据
     * @return 加载后的QPixmap对象
     * 
     * 功能：
     * 1. 尝试直接加载图片
     * 2. 如果失败，通过QImage重新编码（自动清理iCCP）
     * 3. 记录详细的调试信息
     */
    static QPixmap loadImageSafely(const QByteArray &imageData)
    {
        if (imageData.isEmpty()) {
            qDebug() << "❌ ImageHelper: 图片数据为空";
            return QPixmap();
        }
        
        QPixmap pix;
        
        // 方法1：尝试直接加载
        if (pix.loadFromData(imageData)) {
            qDebug() << "✅ ImageHelper: 图片直接加载成功，尺寸:" 
                     << pix.width() << "x" << pix.height();
            return pix;
        }
        
        qDebug() << "⚠️  ImageHelper: 直接加载失败，尝试重新编码...";
        
        // 方法2：通过QImage重新编码（会自动清理iCCP）
        QImage img;
        if (img.loadFromData(imageData)) {
            pix = QPixmap::fromImage(img);
            
            if (!pix.isNull()) {
                qDebug() << "✅ ImageHelper: 重新编码成功，尺寸:" 
                         << pix.width() << "x" << pix.height();
                return pix;
            }
        }
        
        // 方法3：尝试转换为JPEG格式
        qDebug() << "⚠️  ImageHelper: 重新编码失败，尝试JPEG转换...";
        
        QImage tempImg;
        if (tempImg.loadFromData(imageData)) {
            QByteArray jpegData;
            QBuffer buffer(&jpegData);
            buffer.open(QIODevice::WriteOnly);
            
            if (tempImg.save(&buffer, "JPEG", 95)) {
                if (pix.loadFromData(jpegData)) {
                    qDebug() << "✅ ImageHelper: JPEG转换成功";
                    return pix;
                }
            }
        }
        
        // 所有方法都失败
        qDebug() << "❌ ImageHelper: 无法加载图片，数据大小:" << imageData.size() << "字节";
        
        // 输出文件头信息用于调试
        if (imageData.size() >= 8) {
            QByteArray header = imageData.left(8);
            qDebug() << "   文件头（十六进制）:" << header.toHex();
        }
        
        return QPixmap();
    }
    
    /**
     * @brief 清理图片的iCCP配置文件
     * @param imageData 原始图片数据
     * @return 清理后的图片数据
     * 
     * 功能：
     * 通过重新编码移除PNG的iCCP配置文件
     */
    static QByteArray cleanImageData(const QByteArray &imageData)
    {
        QImage img;
        if (!img.loadFromData(imageData)) {
            qDebug() << "❌ ImageHelper: 无法加载图片进行清理";
            return imageData;  // 返回原始数据
        }
        
        // 重新保存为PNG（会自动移除iCCP）
        QByteArray cleanData;
        QBuffer buffer(&cleanData);
        buffer.open(QIODevice::WriteOnly);
        
        if (img.save(&buffer, "PNG")) {
            qDebug() << "✅ ImageHelper: 图片清理成功，原始大小:" << imageData.size() 
                     << "清理后:" << cleanData.size();
            return cleanData;
        }
        
        qDebug() << "❌ ImageHelper: 图片清理失败";
        return imageData;  // 返回原始数据
    }
    
    /**
     * @brief 转换图片为JPEG格式
     * @param imageData 原始图片数据
     * @param quality 质量（0-100，默认95）
     * @return JPEG格式的图片数据
     */
    static QByteArray convertToJPEG(const QByteArray &imageData, int quality = 95)
    {
        QImage img;
        if (!img.loadFromData(imageData)) {
            qDebug() << "❌ ImageHelper: 无法加载图片进行JPEG转换";
            return QByteArray();
        }
        
        QByteArray jpegData;
        QBuffer buffer(&jpegData);
        buffer.open(QIODevice::WriteOnly);
        
        if (img.save(&buffer, "JPEG", quality)) {
            qDebug() << "✅ ImageHelper: JPEG转换成功，原始大小:" << imageData.size() 
                     << "转换后:" << jpegData.size();
            return jpegData;
        }
        
        qDebug() << "❌ ImageHelper: JPEG转换失败";
        return QByteArray();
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
     * @brief 创建圆形头像
     * @param pix 原始图片
     * @param size 目标尺寸
     * @return 圆形头像
     */
    static QPixmap createCircularAvatar(const QPixmap &pix, const QSize &size)
    {
        if (pix.isNull()) {
            return QPixmap();
        }
        
        // 缩放图片
        QPixmap scaled = pix.scaled(size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        
        // 创建圆形遮罩
        QPixmap circular(size);
        circular.fill(Qt::transparent);
        
        QPainter painter(&circular);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QBrush(scaled));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(0, 0, size.width(), size.height());
        
        return circular;
    }
};

#endif // IMAGEHELPER_H
