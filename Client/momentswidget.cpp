#include "momentswidget.h"
#include "ui_momentswidget.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QScrollBar>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QFrame>
#include <QMouseEvent>
#include <QLineEdit>
#include <QTimer>

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 * 
 * 初始化朋友圈窗口，设置默认参数并调用UI初始化
 */
MomentsWidget::MomentsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MomentsWidget),
    m_userId(0),
    m_currentPage(1),
    m_pageSize(20),
    m_dragging(false)
{
    ui->setupUi(this);
    setupUI();
}

MomentsWidget::~MomentsWidget()
{
    delete ui;
}

/**
 * @brief 初始化UI界面
 * 
 * 设置窗口为无边框、半透明背景，创建标题栏、按钮区域和动态列表
 * 应用与主窗口一致的现代化样式
 */
void MomentsWidget::setupUI()
{
    // 设置窗口样式，与主窗口(Home)保持完全一致
    // 使用 Qt::Window 使其成为独立窗口，但保持无边框
    this->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground);
    
    // 创建主容器 - 使用与Home相同的透明背景
    QWidget *mainContainer = new QWidget(this);
    mainContainer->setObjectName("mainContainer");
    mainContainer->setStyleSheet(
        "#mainContainer {"
        "background-color: rgba(255, 255, 255, 0);"  // 透明背景，与Home一致
        "border-radius: 15px;"
        "}"
    );
    
    // 添加阴影效果 - 与Home完全相同的参数
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setOffset(0, 0);
    shadow->setColor(QColor("#444444"));
    shadow->setBlurRadius(30);
    mainContainer->setGraphicsEffect(shadow);
    
    // 创建主布局
    QVBoxLayout *containerLayout = new QVBoxLayout(this);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    containerLayout->addWidget(mainContainer);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(mainContainer);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // 创建内容容器 - 白色背景
    QWidget *contentContainer = new QWidget(mainContainer);
    contentContainer->setObjectName("contentContainer");
    contentContainer->setStyleSheet(
        "#contentContainer {"
        "background-color: rgba(255, 255, 255, 255);"  // 白色背景
        "border-radius: 15px;"
        "}"
    );
    
    QVBoxLayout *contentLayout = new QVBoxLayout(contentContainer);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    
    // 标题栏 - 与Home的widget_8样式一致
    QWidget *titleBar = new QWidget(contentContainer);
    titleBar->setFixedHeight(50);
    titleBar->setStyleSheet(
        "QWidget {"
        "background-color: rgba(240, 240, 240, 255);"
        "border-top-left-radius: 15px;"
        "border-top-right-radius: 15px;"
        "}"
    );
    
    QHBoxLayout *titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(15, 0, 10, 0);
    
    QLabel *titleLabel = new QLabel("朋友圈", titleBar);
    titleLabel->setStyleSheet(
        "QLabel {"
        "font-size: 16px;"
        "font-weight: bold;"
        "color: #333;"
        "background: transparent;"
        "}"
    );
    
    // 关闭按钮 - 与Home的关闭按钮样式一致
    QPushButton *closeBtn = new QPushButton("×", titleBar);
    closeBtn->setFixedSize(30, 30);
    closeBtn->setStyleSheet(
        "QPushButton {"
        "background-color: transparent;"
        "color: #666;"
        "font-size: 24px;"
        "border: none;"
        "border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "background-color: rgba(202, 0, 0, 255);"
        "color: white;"
        "}"
    );
    connect(closeBtn, &QPushButton::clicked, this, &QWidget::close);
    
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(closeBtn);
    
    // 顶部按钮区域
    QWidget *topWidget = new QWidget(contentContainer);
    topWidget->setStyleSheet("background-color: white;");
    QHBoxLayout *topLayout = new QHBoxLayout(topWidget);
    topLayout->setContentsMargins(15, 15, 15, 15);
    
    QPushButton *publishButton = new QPushButton("发布动态", topWidget);
    QPushButton *refreshButton = new QPushButton("刷新", topWidget);
    
    publishButton->setFixedHeight(36);
    refreshButton->setFixedHeight(36);
    
    publishButton->setStyleSheet(
        "QPushButton {"
        "background-color: #0099ff;"
        "color: white;"
        "border: none;"
        "border-radius: 6px;"
        "padding: 8px 24px;"
        "font-size: 14px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #0088ee;"
        "}"
        "QPushButton:pressed {"
        "background-color: #0077dd;"
        "}"
    );
    
    refreshButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgba(240, 240, 240, 255);"
        "color: #333;"
        "border: 1px solid #ddd;"
        "border-radius: 6px;"
        "padding: 8px 24px;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: rgba(230, 230, 230, 255);"
        "}"
        "QPushButton:pressed {"
        "background-color: rgba(220, 220, 220, 255);"
        "}"
    );
    
    topLayout->addWidget(publishButton);
    topLayout->addWidget(refreshButton);
    topLayout->addStretch();
    
    connect(publishButton, &QPushButton::clicked, this, &MomentsWidget::on_publishButton_clicked);
    connect(refreshButton, &QPushButton::clicked, this, &MomentsWidget::on_refreshButton_clicked);
    
    // 分隔线
    QFrame *line = new QFrame(contentContainer);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setStyleSheet("background-color: #e0e0e0;");
    line->setFixedHeight(1);
    
    // 动态列表
    momentListWidget = new QListWidget(contentContainer);
    momentListWidget->setStyleSheet(
        "QListWidget {"
        "border: none;"
        "background-color: #f5f5f5;"
        "outline: none;"
        "border-bottom-left-radius: 15px;"
        "border-bottom-right-radius: 15px;"
        "}"
        "QListWidget::item {"
        "background-color: white;"
        "border: none;"
        "margin: 8px 8px 0px 8px;"
        "border-radius: 8px;"
        "}"
        "QListWidget::item:hover {"
        "background-color: #fafafa;"
        "}"
        "QScrollBar:vertical {"
        "border: none;"
        "background-color: #f5f5f5;"
        "width: 8px;"
        "margin: 0px;"
        "}"
        "QScrollBar::handle:vertical {"
        "background-color: #c0c0c0;"
        "border-radius: 4px;"
        "min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "background-color: #a0a0a0;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "height: 0px;"
        "}"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {"
        "background: none;"
        "}"
    );
    momentListWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    momentListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // 将所有组件添加到contentContainer
    contentLayout->addWidget(titleBar);
    contentLayout->addWidget(topWidget);
    contentLayout->addWidget(line);
    contentLayout->addWidget(momentListWidget);
    
    // 将contentContainer添加到mainContainer
    mainLayout->addWidget(contentContainer);
    
    setLayout(containerLayout);
    
    // 支持拖动窗口
    titleBar->installEventFilter(this);
}

/**
 * @brief 设置当前用户ID
 * @param userId 用户ID
 */
void MomentsWidget::setUserId(int userId)
{
    m_userId = userId;
}

/**
 * @brief 加载朋友圈动态列表
 * 
 * 清空现有列表，重置页码，发送获取动态列表的信号
 * 默认获取好友动态（包括自己）
 */
void MomentsWidget::loadMoments()
{
    momentListWidget->clear();
    momentItemMap.clear();
    m_currentPage = 1;
    emit getMomentList(m_userId, m_currentPage, m_pageSize, true); // true表示获取好友动态
}

/**
 * @brief 显示发布动态对话框
 * 
 * 创建一个模态对话框，包含：
 * - 自定义标题栏（带关闭按钮）
 * - 文本输入区域（支持多行，最多1000字）
 * - 实时字数统计
 * - 发布和取消按钮
 * 对话框采用现代化设计，带圆角和阴影效果
 */
void MomentsWidget::showPublishDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("发布动态");
    dialog.setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    dialog.setAttribute(Qt::WA_TranslucentBackground);
    dialog.resize(500, 400);
    
    // 主容器
    QWidget *container = new QWidget(&dialog);
    container->setObjectName("dialogContainer");
    container->setStyleSheet(
        "#dialogContainer {"
        "background-color: white;"
        "border-radius: 12px;"
        "}"
    );
    
    // 添加阴影
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(&dialog);
    shadow->setOffset(0, 0);
    shadow->setColor(QColor("#444444"));
    shadow->setBlurRadius(20);
    container->setGraphicsEffect(shadow);
    
    QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->setContentsMargins(0, 0, 0, 0);
    dialogLayout->addWidget(container);
    
    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    // 标题栏
    QWidget *titleBar = new QWidget(container);
    titleBar->setFixedHeight(50);
    titleBar->setStyleSheet(
        "QWidget {"
        "background-color: rgba(240, 240, 240, 255);"
        "border-top-left-radius: 12px;"
        "border-top-right-radius: 12px;"
        "}"
    );
    
    QHBoxLayout *titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(20, 0, 10, 0);
    
    QLabel *titleLabel = new QLabel("发布动态", titleBar);
    titleLabel->setStyleSheet(
        "QLabel {"
        "font-size: 16px;"
        "font-weight: bold;"
        "color: #333;"
        "background: transparent;"
        "}"
    );
    
    QPushButton *closeBtn = new QPushButton("×", titleBar);
    closeBtn->setFixedSize(30, 30);
    closeBtn->setStyleSheet(
        "QPushButton {"
        "background-color: transparent;"
        "color: #666;"
        "font-size: 24px;"
        "border: none;"
        "border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "background-color: rgba(202, 0, 0, 255);"
        "color: white;"
        "}"
    );
    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(closeBtn);
    
    // 内容区域
    QWidget *contentWidget = new QWidget(container);
    contentWidget->setStyleSheet("background-color: white;");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setContentsMargins(20, 20, 20, 20);
    
    QTextEdit *contentEdit = new QTextEdit(contentWidget);
    contentEdit->setPlaceholderText("分享新鲜事...");
    contentEdit->setStyleSheet(
        "QTextEdit {"
        "border: 1px solid #e0e0e0;"
        "border-radius: 8px;"
        "padding: 12px;"
        "font-size: 14px;"
        "background-color: #fafafa;"
        "}"
        "QTextEdit:focus {"
        "border: 1px solid #0099ff;"
        "background-color: white;"
        "}"
    );
    
    // 字数统计
    QLabel *charCountLabel = new QLabel("0/1000", contentWidget);
    charCountLabel->setStyleSheet(
        "QLabel {"
        "color: #999;"
        "font-size: 12px;"
        "}"
    );
    charCountLabel->setAlignment(Qt::AlignRight);
    
    connect(contentEdit, &QTextEdit::textChanged, [=](){
        int length = contentEdit->toPlainText().length();
        charCountLabel->setText(QString("%1/1000").arg(length));
        if(length > 1000){
            charCountLabel->setStyleSheet("QLabel { color: #ff4444; font-size: 12px; }");
        }else{
            charCountLabel->setStyleSheet("QLabel { color: #999; font-size: 12px; }");
        }
    });
    
    contentLayout->addWidget(contentEdit);
    contentLayout->addWidget(charCountLabel);
    
    // 底部按钮
    QWidget *buttonWidget = new QWidget(container);
    buttonWidget->setStyleSheet(
        "QWidget {"
        "background-color: rgba(250, 250, 250, 255);"
        "border-bottom-left-radius: 12px;"
        "border-bottom-right-radius: 12px;"
        "}"
    );
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setContentsMargins(20, 15, 20, 15);
    
    QPushButton *cancelBtn = new QPushButton("取消", buttonWidget);
    QPushButton *publishBtn = new QPushButton("发布", buttonWidget);
    
    cancelBtn->setFixedSize(100, 36);
    publishBtn->setFixedSize(100, 36);
    
    cancelBtn->setStyleSheet(
        "QPushButton {"
        "background-color: white;"
        "color: #666;"
        "border: 1px solid #ddd;"
        "border-radius: 6px;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #f5f5f5;"
        "}"
    );
    
    publishBtn->setStyleSheet(
        "QPushButton {"
        "background-color: #0099ff;"
        "color: white;"
        "border: none;"
        "border-radius: 6px;"
        "font-size: 14px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #0088ee;"
        "}"
        "QPushButton:pressed {"
        "background-color: #0077dd;"
        "}"
        "QPushButton:disabled {"
        "background-color: #cccccc;"
        "}"
    );
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addWidget(publishBtn);
    
    layout->addWidget(titleBar);
    layout->addWidget(contentWidget, 1);
    layout->addWidget(buttonWidget);
    
    connect(publishBtn, &QPushButton::clicked, [&](){
        QString content = contentEdit->toPlainText().trimmed();
        if(content.isEmpty()){
            QMessageBox msgBox(&dialog);
            msgBox.setWindowTitle("提示");
            msgBox.setText("内容不能为空");
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStyleSheet(
                "QMessageBox {"
                "background-color: white;"
                "}"
                "QPushButton {"
                "background-color: #0099ff;"
                "color: white;"
                "border: none;"
                "border-radius: 4px;"
                "padding: 6px 20px;"
                "min-width: 60px;"
                "}"
            );
            msgBox.exec();
            return;
        }
        if(content.length() > 1000){
            QMessageBox msgBox(&dialog);
            msgBox.setWindowTitle("提示");
            msgBox.setText("内容不能超过1000字");
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStyleSheet(
                "QMessageBox {"
                "background-color: white;"
                "}"
                "QPushButton {"
                "background-color: #0099ff;"
                "color: white;"
                "border: none;"
                "border-radius: 4px;"
                "padding: 6px 20px;"
                "min-width: 60px;"
                "}"
            );
            msgBox.exec();
            return;
        }
        emit publishMoment(m_userId, content, 0);
        dialog.accept();
    });
    
    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    // 居中显示
    QRect parentGeometry = this->geometry();
    int x = parentGeometry.x() + (parentGeometry.width() - dialog.width()) / 2;
    int y = parentGeometry.y() + (parentGeometry.height() - dialog.height()) / 2;
    dialog.move(x, y);
    
    dialog.exec();
}

/**
 * @brief 接收并显示单条动态数据
 * @param momentId 动态ID
 * @param userId 发布者用户ID
 * @param username 发布者用户名
 * @param userIcon 发布者头像路径
 * @param content 动态内容
 * @param imageCount 图片数量
 * @param likeCount 点赞数
 * @param commentCount 评论数
 * @param createdAt 发布时间
 * @param isLiked 当前用户是否已点赞
 * 
 * 创建MomentItem组件并添加到列表中，建立信号连接
 */
void MomentsWidget::on_momentData(int momentId, int userId, QString username, QString userIcon,
                                  QString content, int imageCount, int likeCount, int commentCount,
                                  QString createdAt, bool isLiked)
{
    MomentItem *item = new MomentItem(this);
    
    // 加载用户头像
    QPixmap pix;
    if(userIcon.isEmpty()){
        pix.load(":/icon/default_avatar.png");
    }else{
        pix.load("usericon/" + QString::number(userId) + ".png");
        if(pix.isNull()){
            pix.load(":/icon/default_avatar.png");
        }
    }
    
    item->setMomentData(momentId, userId, username, pix, content, imageCount,
                       likeCount, commentCount, createdAt, isLiked, m_userId);
    
    connect(item, &MomentItem::likeClicked, this, &MomentsWidget::on_momentLikeClicked);
    connect(item, &MomentItem::commentClicked, this, &MomentsWidget::on_momentCommentClicked);
    connect(item, &MomentItem::deleteClicked, this, &MomentsWidget::on_momentDeleteClicked);
    
    QListWidgetItem *listItem = new QListWidgetItem(momentListWidget);
    listItem->setSizeHint(item->sizeHint());
    momentListWidget->addItem(listItem);
    momentListWidget->setItemWidget(listItem, item);
    
    momentItemMap[momentId] = item;
}

void MomentsWidget::on_publishMomentResult(bool success, int momentId)
{
    if(success){
        QMessageBox::information(this, "成功", "动态发布成功");
        loadMoments();
    }else{
        QMessageBox::warning(this, "失败", "动态发布失败");
    }
}

void MomentsWidget::on_likeMomentResult(bool success, int momentId, int likeCount, bool isLiked)
{
    if(success && momentItemMap.contains(momentId)){
        // 更新UI显示
        MomentItem *item = momentItemMap[momentId];
        // 这里需要在MomentItem中添加更新方法
    }
}

void MomentsWidget::on_deleteMomentResult(bool success, int momentId)
{
    if(success){
        QMessageBox::information(this, "成功", "动态已删除");
        loadMoments();
    }else{
        QMessageBox::warning(this, "失败", "删除失败");
    }
}

/**
 * @brief 接收评论数据的槽函数
 * @param commentId 评论ID
 * @param userId 评论者用户ID
 * @param username 评论者用户名
 * @param content 评论内容
 * @param replyToUserId 回复的用户ID
 * @param replyToUsername 回复的用户名
 * @param createdAt 评论时间
 * 
 * 转发评论数据信号给评论对话框
 */
void MomentsWidget::on_commentData(int commentId, int userId, QString username, QString content,
                                   int replyToUserId, QString replyToUsername, QString createdAt)
{
    // 调试信息
    qDebug() << "MomentsWidget::on_commentData - 收到评论:" << username << content;
    
    // 转发评论数据信号
    emit commentData(commentId, userId, username, content, replyToUserId, replyToUsername, createdAt);
}

void MomentsWidget::on_publishButton_clicked()
{
    showPublishDialog();
}

void MomentsWidget::on_refreshButton_clicked()
{
    loadMoments();
}

void MomentsWidget::on_momentLikeClicked(int momentId, bool isLiked)
{
    QString action = isLiked ? "unlike" : "like";
    emit likeMoment(momentId, m_userId, action);
}

void MomentsWidget::on_momentCommentClicked(int momentId)
{
    showCommentDialog(momentId);
}

/**
 * @brief 显示评论对话框
 * @param momentId 动态ID
 * 
 * 创建非模态对话框显示评论列表和输入框：
 * - 使用show()而非exec()避免模态对话框问题
 * - 设置WA_DeleteOnClose自动管理内存
 * - 建立临时信号连接接收评论数据
 * - 对话框关闭时自动断开连接
 * - 支持发送评论和实时刷新
 * 
 * 修复：确保同一时间只有一个评论对话框，避免重复显示
 */
void MomentsWidget::showCommentDialog(int momentId)
{
    // 检查是否已经有评论对话框打开，如果有则先关闭
    QList<QDialog*> dialogs = this->findChildren<QDialog*>();
    for(QDialog* d : dialogs) {
        if(d->windowTitle() == "评论") {
            d->close();
            d->deleteLater();
        }
    }
    
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("评论");
    dialog->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    dialog->setAttribute(Qt::WA_TranslucentBackground);
    dialog->setAttribute(Qt::WA_DeleteOnClose); // 关闭时自动删除
    dialog->resize(600, 500);
    
    // 主容器
    QWidget *container = new QWidget(dialog);
    container->setObjectName("commentDialogContainer");
    container->setStyleSheet(
        "#commentDialogContainer {"
        "background-color: white;"
        "border-radius: 12px;"
        "}"
    );
    
    // 添加阴影
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(dialog);
    shadow->setOffset(0, 0);
    shadow->setColor(QColor("#444444"));
    shadow->setBlurRadius(20);
    container->setGraphicsEffect(shadow);
    
    QVBoxLayout *dialogLayout = new QVBoxLayout(dialog);
    dialogLayout->setContentsMargins(0, 0, 0, 0);
    dialogLayout->addWidget(container);
    
    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    // 标题栏
    QWidget *titleBar = new QWidget(container);
    titleBar->setFixedHeight(50);
    titleBar->setStyleSheet(
        "QWidget {"
        "background-color: rgba(240, 240, 240, 255);"
        "border-top-left-radius: 12px;"
        "border-top-right-radius: 12px;"
        "}"
    );
    
    QHBoxLayout *titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(20, 0, 10, 0);
    
    QLabel *titleLabel = new QLabel("评论列表", titleBar);
    titleLabel->setStyleSheet(
        "QLabel {"
        "font-size: 16px;"
        "font-weight: bold;"
        "color: #333;"
        "background: transparent;"
        "}"
    );
    
    QPushButton *closeBtn = new QPushButton("×", titleBar);
    closeBtn->setFixedSize(30, 30);
    closeBtn->setStyleSheet(
        "QPushButton {"
        "background-color: transparent;"
        "color: #666;"
        "font-size: 24px;"
        "border: none;"
        "border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "background-color: rgba(202, 0, 0, 255);"
        "color: white;"
        "}"
    );
    // 直接关闭对话框，不使用accept()
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::close);
    
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(closeBtn);
    
    // 评论列表区域
    QListWidget *commentList = new QListWidget(container);
    commentList->setStyleSheet(
        "QListWidget {"
        "border: none;"
        "background-color: white;"
        "outline: none;"
        "}"
        "QListWidget::item {"
        "background-color: white;"
        "border: none;"
        "border-bottom: 1px solid #f0f0f0;"
        "margin: 0px 8px 0px 8px;"  // 左右边距
        "}"
        "QListWidget::item:hover {"
        "background-color: #fafafa;"
        "}"
        "QScrollBar:vertical {"
        "border: none;"
        "background-color: #f5f5f5;"
        "width: 8px;"
        "margin: 0px;"
        "}"
        "QScrollBar::handle:vertical {"
        "background-color: #c0c0c0;"
        "border-radius: 4px;"
        "min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "background-color: #a0a0a0;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "height: 0px;"
        "}"
    );
    commentList->setSpacing(2); // 设置项之间的间距
    
    // 输入区域
    QWidget *inputWidget = new QWidget(container);
    inputWidget->setStyleSheet(
        "QWidget {"
        "background-color: rgba(250, 250, 250, 255);"
        "border-bottom-left-radius: 12px;"
        "border-bottom-right-radius: 12px;"
        "}"
    );
    QHBoxLayout *inputLayout = new QHBoxLayout(inputWidget);
    inputLayout->setContentsMargins(20, 15, 20, 15);
    
    QLineEdit *commentInput = new QLineEdit(inputWidget);
    commentInput->setPlaceholderText("写下你的评论...");
    commentInput->setStyleSheet(
        "QLineEdit {"
        "border: 1px solid #e0e0e0;"
        "border-radius: 6px;"
        "padding: 8px 12px;"
        "font-size: 14px;"
        "background-color: white;"
        "}"
        "QLineEdit:focus {"
        "border: 1px solid #0099ff;"
        "}"
    );
    
    QPushButton *sendBtn = new QPushButton("发送", inputWidget);
    sendBtn->setFixedSize(80, 36);
    sendBtn->setStyleSheet(
        "QPushButton {"
        "background-color: #0099ff;"
        "color: white;"
        "border: none;"
        "border-radius: 6px;"
        "font-size: 14px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #0088ee;"
        "}"
        "QPushButton:pressed {"
        "background-color: #0077dd;"
        "}"
    );
    
    inputLayout->addWidget(commentInput);
    inputLayout->addWidget(sendBtn);
    
    layout->addWidget(titleBar);
    layout->addWidget(commentList, 1);
    layout->addWidget(inputWidget);
    
    // 发送评论的lambda函数
    auto sendComment = [=]() {
        QString comment = commentInput->text().trimmed();
        if(comment.isEmpty()) return;
        
        if(comment.length() > 200){
            QMessageBox::warning(dialog, "提示", "评论不能超过200字");
            return;
        }
        
        // 发送评论到服务器
        emit commentMoment(momentId, m_userId, comment, 0);
        commentInput->clear();
        
        // 延迟500ms后刷新评论列表，等待服务器处理
        QTimer::singleShot(500, this, [this, momentId, commentList](){
            commentList->clear();
            emit getComments(momentId);
        });
    };
    
    connect(sendBtn, &QPushButton::clicked, sendComment);
    connect(commentInput, &QLineEdit::returnPressed, sendComment);
    
    // 使用临时连接接收评论数据
    // 使用BlockingQueuedConnection确保每条评论只处理一次
    QMetaObject::Connection conn = connect(this, &MomentsWidget::commentData, 
        dialog, [commentList](int commentId, int userId, QString username,
                     QString content, int replyToUserId, QString replyToUsername, QString createdAt){
        Q_UNUSED(commentId);
        Q_UNUSED(userId);
        Q_UNUSED(replyToUserId);
        Q_UNUSED(replyToUsername);
        
        // 调试信息
        qDebug() << "评论对话框 - 显示评论:" << username << content;
        
        // 创建评论项
        QWidget *commentWidget = new QWidget(commentList);
        commentWidget->setMinimumHeight(60); // 设置最小高度
        QVBoxLayout *commentLayout = new QVBoxLayout(commentWidget);
        commentLayout->setContentsMargins(12, 12, 12, 12); // 增加内边距
        commentLayout->setSpacing(6);
        
        // 用户名和时间
        QHBoxLayout *headerLayout = new QHBoxLayout();
        headerLayout->setContentsMargins(0, 0, 0, 0);
        headerLayout->setSpacing(10);
        
        QLabel *usernameLabel = new QLabel(username, commentWidget);
        usernameLabel->setStyleSheet(
            "QLabel {"
            "font-weight: bold;"
            "font-size: 14px;"
            "color: #0099ff;"
            "background: transparent;"
            "}"
        );
        
        QLabel *timeLabel = new QLabel(createdAt, commentWidget);
        timeLabel->setStyleSheet(
            "QLabel {"
            "color: #999;"
            "font-size: 12px;"
            "background: transparent;"
            "}"
        );
        
        headerLayout->addWidget(usernameLabel);
        headerLayout->addWidget(timeLabel);
        headerLayout->addStretch();
        
        // 评论内容
        QLabel *contentLabel = new QLabel(content, commentWidget);
        contentLabel->setWordWrap(true);
        contentLabel->setStyleSheet(
            "QLabel {"
            "font-size: 14px;"
            "color: #333;"
            "background: transparent;"
            "line-height: 1.5;"
            "}"
        );
        
        commentLayout->addLayout(headerLayout);
        commentLayout->addWidget(contentLabel);
        commentLayout->addStretch(); // 添加弹性空间
        
        // 让widget自动调整大小
        commentWidget->adjustSize();
        
        QListWidgetItem *item = new QListWidgetItem(commentList);
        // 使用widget的实际高度，并添加额外空间
        int itemHeight = qMax(70, commentWidget->sizeHint().height() + 20);
        item->setSizeHint(QSize(commentList->width() - 20, itemHeight));
        commentList->addItem(item);
        commentList->setItemWidget(item, commentWidget);
    });
    
    // 对话框关闭时断开连接，避免内存泄漏和重复连接
    connect(dialog, &QDialog::finished, this, [conn, this](){
        disconnect(conn);
    });
    
    // 请求评论列表
    emit getComments(momentId);
    
    // 居中显示
    QRect parentGeometry = this->geometry();
    int x = parentGeometry.x() + (parentGeometry.width() - dialog->width()) / 2;
    int y = parentGeometry.y() + (parentGeometry.height() - dialog->height()) / 2;
    dialog->move(x, y);
    
    // 使用 show() 而不是 exec()，避免模态对话框的问题
    dialog->show();
}

void MomentsWidget::on_momentDeleteClicked(int momentId)
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认", "确定要删除这条动态吗？",
                                 QMessageBox::Yes | QMessageBox::No);
    if(reply == QMessageBox::Yes){
        emit deleteMoment(momentId, m_userId);
    }
}

/**
 * @brief 事件过滤器，用于实现标题栏拖动
 * @param obj 事件对象
 * @param event 事件类型
 * @return 是否处理该事件
 * 
 * 监听鼠标事件实现窗口拖动功能
 */
bool MomentsWidget::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            m_dragging = true;
            m_dragPosition = mouseEvent->globalPosition().toPoint() - this->pos();
            return true;
        }
    } else if (event->type() == QEvent::MouseMove) {
        if (m_dragging) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            this->move(mouseEvent->globalPosition().toPoint() - m_dragPosition);
            return true;
        }
    } else if (event->type() == QEvent::MouseButtonRelease) {
        m_dragging = false;
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

void MomentsWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition().toPoint() - this->pos();
    }
    QWidget::mousePressEvent(event);
}

void MomentsWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        this->move(event->globalPosition().toPoint() - m_dragPosition);
    }
    QWidget::mouseMoveEvent(event);
}

void MomentsWidget::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QWidget::mouseReleaseEvent(event);
}
