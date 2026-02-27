#ifndef MOMENTSWIDGET_H
#define MOMENTSWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QDialog>
#include <QMap>
#include "momentitem.h"

namespace Ui {
class MomentsWidget;
}

/**
 * @brief 朋友圈主窗口类
 * 
 * 负责显示朋友圈动态列表，提供发布、点赞、评论、删除等功能
 * 采用无边框设计，支持窗口拖动
 */
class MomentsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MomentsWidget(QWidget *parent = nullptr);
    ~MomentsWidget();
    
    /**
     * @brief 设置当前用户ID
     * @param userId 用户ID
     */
    void setUserId(int userId);
    
    /**
     * @brief 加载动态列表
     * 清空现有列表并重新请求第一页数据
     */
    void loadMoments();

private:
    Ui::MomentsWidget *ui;
    int m_userId;              // 当前用户ID
    int m_currentPage;         // 当前页码
    int m_pageSize;            // 每页显示数量
    QListWidget *momentListWidget;  // 动态列表控件
    QMap<int, MomentItem*> momentItemMap;  // 动态ID到动态项的映射
    
    // 窗口拖动相关
    bool m_dragging;           // 是否正在拖动
    QPoint m_dragPosition;     // 拖动起始位置
    
    /**
     * @brief 初始化UI界面
     * 创建标题栏、按钮、动态列表等组件
     */
    void setupUI();
    
    /**
     * @brief 显示发布动态对话框
     */
    void showPublishDialog();

protected:
    // 事件过滤器，用于处理标题栏的拖动
    bool eventFilter(QObject *obj, QEvent *event) override;
    
    // 鼠标事件处理，实现窗口拖动
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

public slots:
    /**
     * @brief 接收动态数据
     * @param momentId 动态ID
     * @param userId 发布者ID
     * @param username 发布者用户名
     * @param userIcon 发布者头像路径
     * @param content 动态内容
     * @param imageCount 图片数量
     * @param likeCount 点赞数
     * @param commentCount 评论数
     * @param createdAt 发布时间
     * @param isLiked 当前用户是否已点赞
     */
    void on_momentData(int momentId, int userId, QString username, QString userIcon,
                      QString content, int imageCount, int likeCount, int commentCount,
                      QString createdAt, bool isLiked);
    
    /**
     * @brief 接收发布动态结果
     * @param success 是否成功
     * @param momentId 动态ID
     */
    void on_publishMomentResult(bool success, int momentId);
    
    /**
     * @brief 接收点赞操作结果
     * @param success 是否成功
     * @param momentId 动态ID
     * @param likeCount 最新点赞数
     * @param isLiked 最新点赞状态
     */
    void on_likeMomentResult(bool success, int momentId, int likeCount, bool isLiked);
    
    /**
     * @brief 接收删除动态结果
     * @param success 是否成功
     * @param momentId 动态ID
     */
    void on_deleteMomentResult(bool success, int momentId);
    
    /**
     * @brief 接收评论数据
     * @param commentId 评论ID
     * @param userId 评论者ID
     * @param username 评论者用户名
     * @param content 评论内容
     * @param replyToUserId 回复的用户ID（0表示不是回复）
     * @param replyToUsername 回复的用户名
     * @param createdAt 评论时间
     */
    void on_commentData(int commentId, int userId, QString username, QString content,
                       int replyToUserId, QString replyToUsername, QString createdAt);

private slots:
    // 发布按钮点击
    void on_publishButton_clicked();
    
    // 刷新按钮点击
    void on_refreshButton_clicked();
    
    /**
     * @brief 动态点赞按钮点击
     * @param momentId 动态ID
     * @param isLiked 当前是否已点赞
     */
    void on_momentLikeClicked(int momentId, bool isLiked);
    
    /**
     * @brief 动态评论按钮点击
     * @param momentId 动态ID
     */
    void on_momentCommentClicked(int momentId);
    
    /**
     * @brief 动态删除按钮点击
     * @param momentId 动态ID
     */
    void on_momentDeleteClicked(int momentId);
    
    /**
     * @brief 显示评论对话框
     * @param momentId 动态ID
     */
    void showCommentDialog(int momentId);

signals:
    // 发布动态信号
    void publishMoment(int userId, QString content, int imageCount);
    
    // 获取动态列表信号
    void getMomentList(int userId, int page, int pageSize, bool friendsOnly);
    
    // 点赞/取消点赞信号
    void likeMoment(int momentId, int userId, QString action);
    
    // 评论动态信号
    void commentMoment(int momentId, int userId, QString content, int replyToUserId);
    
    // 删除动态信号
    void deleteMoment(int momentId, int userId);
    
    // 获取评论列表信号
    void getComments(int momentId);
    
    /**
     * @brief 内部信号，用于在评论对话框中传递评论数据
     * 这个信号用于将从服务端接收的评论数据转发到评论对话框
     */
    void commentData(int commentId, int userId, QString username, QString content,
                    int replyToUserId, QString replyToUsername, QString createdAt);
};

#endif // MOMENTSWIDGET_H
