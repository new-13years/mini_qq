// 在 Client/home.cpp 文件末尾添加以下函数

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
