// ============================================
// 文件1: Client/home.cpp 末尾添加以下两个函数
// ============================================

void Home::on_pushButton_moments_clicked()
{
    if(!momentsWidget){
        momentsWidget = new MomentsWidget(this);
        momentsWidget->setUserId(this->id);
        momentsWidget->setWindowFlags(Qt::Window);
        momentsWidget->resize(800, 600);
        
        // 连接MomentsWidget的信号到Home的信号（转发给SendData）
        connect(momentsWidget, &MomentsWidget::publishMoment, 
                this, &Home::publishMoment);
        connect(momentsWidget, &MomentsWidget::getMomentList, 
                this, &Home::getMomentList);
        connect(momentsWidget, &MomentsWidget::likeMoment, 
                this, &Home::likeMoment);
        connect(momentsWidget, &MomentsWidget::commentMoment, 
                this, &Home::commentMoment);
        connect(momentsWidget, &MomentsWidget::deleteMoment, 
                this, &Home::deleteMoment);
        connect(momentsWidget, &MomentsWidget::getComments, 
                this, &Home::getComments);
    }
    
    momentsWidget->show();
    momentsWidget->raise();
    momentsWidget->activateWindow();
    momentsWidget->loadMoments();
}

void Home::connectMomentsSignals(QObject* senddata)
{
    if(!momentsWidget || !senddata) return;
    
    SendData* sd = qobject_cast<SendData*>(senddata);
    if(!sd) return;
    
    // SendData -> MomentsWidget (接收服务器响应)
    connect(sd, &SendData::publishMomentResult, 
            momentsWidget, &MomentsWidget::on_publishMomentResult);
    connect(sd, &SendData::momentData, 
            momentsWidget, &MomentsWidget::on_momentData);
    connect(sd, &SendData::likeMomentResult, 
            momentsWidget, &MomentsWidget::on_likeMomentResult);
    connect(sd, &SendData::deleteMomentResult, 
            momentsWidget, &MomentsWidget::on_deleteMomentResult);
}


// ============================================
// 文件2: Client/form.cpp 
// 在 on_pushButton_clicked() 函数中，找到其他 connect 语句的位置
// 添加以下代码（在 home->show() 之前）
// ============================================

// 朋友圈相关信号连接
connect(home, &Home::publishMoment, senddata, &SendData::on_publishMoment);
connect(home, &Home::getMomentList, senddata, &SendData::on_getMomentList);
connect(home, &Home::likeMoment, senddata, &SendData::on_likeMoment);
connect(home, &Home::commentMoment, senddata, &SendData::on_commentMoment);
connect(home, &Home::deleteMoment, senddata, &SendData::on_deleteMoment);
connect(home, &Home::getComments, senddata, &SendData::on_getComments);


// ============================================
// 文件3: Client/home.ui
// 在 Qt Designer 中添加一个按钮，或者使用现有按钮
// 对象名称设置为: pushButton_moments
// 按钮文本设置为: 朋友圈 或 动态
// ============================================

// 如果不想修改 UI 文件，可以在 Home 构造函数中动态创建按钮：
// 在 Client/home.cpp 的 Home::Home() 构造函数末尾添加：

QPushButton *momentsBtn = new QPushButton("朋友圈", this);
momentsBtn->setGeometry(10, 100, 80, 30); // 根据实际布局调整位置
momentsBtn->setStyleSheet(
    "QPushButton{"
    "background-color: rgba(138, 138, 138,0);"
    "border-radius:4px;"
    "}"
    "QPushButton:hover{"
    "background-color: rgba(138, 138, 138,60);"
    "}"
);
connect(momentsBtn, &QPushButton::clicked, this, &Home::on_pushButton_moments_clicked);


// ============================================
// 编译前的检查清单
// ============================================
// 1. 确保 MySQL 数据库中已执行 moments_tables.sql
// 2. 确保所有文件都已保存
// 3. 清理构建目录: Build -> Clean All
// 4. 重新构建: Build -> Rebuild All
// 5. 如果还有错误，检查 moc 文件是否正确生成
