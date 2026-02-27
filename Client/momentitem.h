#ifndef MOMENTITEM_H
#define MOMENTITEM_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace Ui {
class MomentItem;
}

/**
 * @brief 动态项组件类
 * 
 * 表示朋友圈中的单条动态，包含用户头像、用户名、内容、
 * 点赞按钮、评论按钮、删除按钮等
 */
class MomentItem : public QWidget
{
    Q_OBJECT

public:
    explicit MomentItem(QWidget *parent = nullptr);
    ~MomentItem();
    
    /**
     * @brief 设置动态数据
     * @param momentId 动态ID
     * @param userId 发布者ID
     * @param username 发布者用户名
     * @param userIcon 发布者头像
     * @param content 动态内容
     * @param imageCount 图片数量
     * @param likeCount 点赞数
     * @param commentCount 评论数
     * @param createdAt 发布时间
     * @param isLiked 当前用户是否已点赞
     * @param currentUserId 当前登录用户ID（用于判断是否显示删除按钮）
     */
    void setMomentData(int momentId, int userId, QString username, QPixmap userIcon,
                      QString content, int imageCount, int likeCount, int commentCount,
                      QString createdAt, bool isLiked, int currentUserId);
    
    // 获取动态ID
    int getMomentId() const { return m_momentId; }
    
    // 获取发布者ID
    int getUserId() const { return m_userId; }

private:
    Ui::MomentItem *ui;
    int m_momentId;        // 动态ID
    int m_userId;          // 发布者ID
    int m_currentUserId;   // 当前登录用户ID
    bool m_isLiked;        // 是否已点赞
    int m_likeCount;       // 点赞数
    int m_commentCount;    // 评论数
    
    /**
     * @brief 初始化UI
     * 设置样式和连接信号槽
     */
    void setupUI();
    
    /**
     * @brief 更新点赞按钮状态
     * 根据 m_isLiked 更新按钮图标和颜色
     */
    void updateLikeButton();

signals:
    /**
     * @brief 点赞按钮点击信号
     * @param momentId 动态ID
     * @param isLiked 当前是否已点赞
     */
    void likeClicked(int momentId, bool isLiked);
    
    /**
     * @brief 评论按钮点击信号
     * @param momentId 动态ID
     */
    void commentClicked(int momentId);
    
    /**
     * @brief 删除按钮点击信号
     * @param momentId 动态ID
     */
    void deleteClicked(int momentId);
    
    /**
     * @brief 用户头像点击信号（预留）
     * @param userId 用户ID
     */
    void userClicked(int userId);

private slots:
    // 点赞按钮点击处理
    void on_likeButton_clicked();
    
    // 评论按钮点击处理
    void on_commentButton_clicked();
    
    // 删除按钮点击处理
    void on_deleteButton_clicked();
};

#endif // MOMENTITEM_H
