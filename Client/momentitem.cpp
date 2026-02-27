#include "momentitem.h"
#include "ui_momentitem.h"
#include <QPainter>
#include <QDateTime>

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 * 
 * 初始化动态项组件，设置默认值并调用UI初始化
 */
MomentItem::MomentItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MomentItem),
    m_momentId(0),
    m_userId(0),
    m_currentUserId(0),
    m_isLiked(false),
    m_likeCount(0),
    m_commentCount(0)
{
    ui->setupUi(this);
    setupUI();
}

MomentItem::~MomentItem()
{
    delete ui;
}

/**
 * @brief 初始化UI样式
 * 
 * 设置整体背景色和最小高度，连接按钮信号
 */
void MomentItem::setupUI()
{
    // 设置整体样式
    this->setStyleSheet(
        "QWidget {"
        "background-color: white;"
        "}"
    );
    this->setMinimumHeight(120);
    
    connect(ui->likeButton, &QPushButton::clicked, this, &MomentItem::on_likeButton_clicked);
    connect(ui->commentButton, &QPushButton::clicked, this, &MomentItem::on_commentButton_clicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MomentItem::on_deleteButton_clicked);
}

/**
 * @brief 设置动态数据并更新UI显示
 * @param momentId 动态ID
 * @param userId 发布者用户ID
 * @param username 发布者用户名
 * @param userIcon 发布者头像
 * @param content 动态内容
 * @param imageCount 图片数量
 * @param likeCount 点赞数
 * @param commentCount 评论数
 * @param createdAt 发布时间
 * @param isLiked 当前用户是否已点赞
 * @param currentUserId 当前登录用户ID
 * 
 * 根据传入的数据更新所有UI元素：
 * - 将头像处理成圆形
 * - 设置用户名、时间、内容
 * - 更新点赞和评论数
 * - 根据是否为自己的动态显示删除按钮
 */
void MomentItem::setMomentData(int momentId, int userId, QString username, QPixmap userIcon,
                               QString content, int imageCount, int likeCount, int commentCount,
                               QString createdAt, bool isLiked, int currentUserId)
{
    m_momentId = momentId;
    m_userId = userId;
    m_currentUserId = currentUserId;
    m_isLiked = isLiked;
    m_likeCount = likeCount;
    m_commentCount = commentCount;
    
    // 设置用户头像（圆形）
    QPixmap scaledIcon = userIcon.scaled(50, 50, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    QPixmap circularPixmap(50, 50);
    circularPixmap.fill(Qt::transparent);
    QPainter painter(&circularPixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(scaledIcon));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, 50, 50);
    ui->userIconLabel->setPixmap(circularPixmap);
    ui->userIconLabel->setFixedSize(50, 50);
    
    // 设置用户名
    ui->usernameLabel->setText(username);
    ui->usernameLabel->setStyleSheet(
        "QLabel {"
        "font-weight: bold;"
        "font-size: 15px;"
        "color: #333;"
        "background: transparent;"
        "}"
    );
    
    // 设置时间
    ui->timeLabel->setText(createdAt);
    ui->timeLabel->setStyleSheet(
        "QLabel {"
        "color: #999;"
        "font-size: 12px;"
        "background: transparent;"
        "}"
    );
    
    // 设置内容
    ui->contentLabel->setText(content);
    ui->contentLabel->setWordWrap(true);
    ui->contentLabel->setStyleSheet(
        "QLabel {"
        "font-size: 14px;"
        "color: #333;"
        "line-height: 1.6;"
        "padding: 8px 0;"
        "background: transparent;"
        "}"
    );
    
    // 设置点赞和评论数
    ui->likeCountLabel->setText(QString::number(likeCount));
    ui->likeCountLabel->setStyleSheet(
        "QLabel {"
        "color: #666;"
        "font-size: 13px;"
        "background: transparent;"
        "}"
    );
    
    ui->commentCountLabel->setText(QString::number(commentCount));
    ui->commentCountLabel->setStyleSheet(
        "QLabel {"
        "color: #666;"
        "font-size: 13px;"
        "background: transparent;"
        "}"
    );
    
    // 更新点赞按钮状态
    updateLikeButton();
    
    // 评论按钮样式
    ui->commentButton->setStyleSheet(
        "QPushButton {"
        "background: transparent;"
        "border: none;"
        "color: #666;"
        "font-size: 16px;"
        "padding: 4px;"
        "}"
        "QPushButton:hover {"
        "color: #0099ff;"
        "}"
    );
    ui->commentButton->setText("💬");
    
    // 只有自己的动态才显示删除按钮
    ui->deleteButton->setVisible(userId == currentUserId);
    ui->deleteButton->setStyleSheet(
        "QPushButton {"
        "background: transparent;"
        "border: none;"
        "color: #999;"
        "font-size: 14px;"
        "padding: 4px 8px;"
        "}"
        "QPushButton:hover {"
        "color: #ff4444;"
        "}"
    );
    ui->deleteButton->setText("删除");
    
    // 如果有图片，显示图片数量提示
    if(imageCount > 0){
        ui->imageCountLabel->setText(QString("[%1张图片]").arg(imageCount));
        ui->imageCountLabel->setStyleSheet(
            "QLabel {"
            "color: #0099ff;"
            "font-size: 12px;"
            "background: transparent;"
            "}"
        );
        ui->imageCountLabel->setVisible(true);
    }else{
        ui->imageCountLabel->setVisible(false);
    }
}

/**
 * @brief 更新点赞按钮的显示状态
 * 
 * 根据m_isLiked状态切换按钮图标和颜色：
 * - 已点赞：红色实心❤
 * - 未点赞：灰色空心♡
 */
void MomentItem::updateLikeButton()
{
    if(m_isLiked){
        ui->likeButton->setText("❤");
        ui->likeButton->setStyleSheet(
            "QPushButton {"
            "background: transparent;"
            "border: none;"
            "color: #ff4444;"
            "font-size: 16px;"
            "padding: 4px;"
            "}"
            "QPushButton:hover {"
            "color: #ff6666;"
            "}"
        );
    }else{
        ui->likeButton->setText("♡");
        ui->likeButton->setStyleSheet(
            "QPushButton {"
            "background: transparent;"
            "border: none;"
            "color: #999;"
            "font-size: 16px;"
            "padding: 4px;"
            "}"
            "QPushButton:hover {"
            "color: #ff4444;"
            "}"
        );
    }
}

/**
 * @brief 点赞按钮点击槽函数
 * 
 * 发送点赞/取消点赞信号，传递动态ID和当前点赞状态
 */
void MomentItem::on_likeButton_clicked()
{
    emit likeClicked(m_momentId, m_isLiked);
}

/**
 * @brief 评论按钮点击槽函数
 * 
 * 发送评论按钮点击信号，传递动态ID
 */
void MomentItem::on_commentButton_clicked()
{
    emit commentClicked(m_momentId);
}

/**
 * @brief 删除按钮点击槽函数
 * 
 * 发送删除按钮点击信号，传递动态ID
 */
void MomentItem::on_deleteButton_clicked()
{
    emit deleteClicked(m_momentId);
}
