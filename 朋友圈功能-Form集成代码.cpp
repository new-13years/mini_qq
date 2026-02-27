// 在 Client/form.cpp 的 on_pushButton_clicked() 函数中
// 找到连接 home 和 senddata 信号的地方，添加以下代码：

// ========== 朋友圈相关信号连接 ==========

// Home -> SendData (发送请求到服务器)
connect(home, &Home::publishMoment, senddata, &SendData::on_publishMoment);
connect(home, &Home::getMomentList, senddata, &SendData::on_getMomentList);
connect(home, &Home::likeMoment, senddata, &SendData::on_likeMoment);
connect(home, &Home::commentMoment, senddata, &SendData::on_commentMoment);
connect(home, &Home::deleteMoment, senddata, &SendData::on_deleteMoment);
connect(home, &Home::getComments, senddata, &SendData::on_getComments);

// SendData -> Home (接收服务器响应)
// 注意：这些连接需要在 momentsWidget 创建后才能建立
// 所以可以在 Home::on_pushButton_moments_clicked() 中建立
// 或者使用 Qt::UniqueConnection 标志避免重复连接

// 如果要在这里连接，需要确保 home->momentsWidget 不为空
// 建议的做法是在 Home 类中添加一个公共方法来获取 momentsWidget
// 或者在 Home::on_pushButton_moments_clicked() 中建立这些连接

// 临时方案：使用 QTimer 延迟连接，或者在 Home 中处理
