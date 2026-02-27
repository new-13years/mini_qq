# 需求文档：动态/说说功能

## 简介

为聊天应用添加类似QQ空间说说的动态发布功能，允许用户发布文字、图片动态，并支持好友间的互动（点赞、评论）。

## 术语表

- **System**: 聊天应用系统
- **Moment**: 动态/说说，用户发布的内容单元
- **User**: 系统用户
- **Friend**: 已添加的好友关系
- **Like**: 点赞操作
- **Comment**: 评论内容

## 需求

### 需求 1: 发布文字动态

**用户故事**: 作为用户，我想发布文字动态，以便分享我的想法和状态。

#### 验收标准

1. WHEN 用户输入文字内容并点击发布按钮 THEN THE System SHALL 创建新的动态记录并保存到数据库
2. WHEN 用户输入的文字内容为空或仅包含空白字符 THEN THE System SHALL 拒绝发布并提示用户
3. WHEN 用户输入的文字内容超过1000字符 THEN THE System SHALL 拒绝发布并提示字数限制
4. WHEN 动态发布成功 THEN THE System SHALL 在动态列表顶部显示新发布的动态
5. WHEN 动态发布成功 THEN THE System SHALL 记录发布时间戳

### 需求 2: 发布图片动态

**用户故事**: 作为用户，我想发布带图片的动态，以便更生动地分享内容。

#### 验收标准

1. WHEN 用户选择图片文件并点击发布 THEN THE System SHALL 上传图片到服务器并创建动态记录
2. WHEN 用户选择的图片数量超过9张 THEN THE System SHALL 限制只能选择最多9张图片
3. WHEN 用户选择的单张图片大小超过10MB THEN THE System SHALL 拒绝上传并提示用户
4. WHEN 图片上传失败 THEN THE System SHALL 提示用户上传失败并允许重试
5. THE System SHALL 支持常见图片格式（jpg, png, gif）

### 需求 3: 查看动态列表

**用户故事**: 作为用户，我想查看好友的动态列表，以便了解好友的最新状态。

#### 验收标准

1. WHEN 用户打开动态页面 THEN THE System SHALL 显示所有好友的动态列表（按时间倒序）
2. WHEN 动态列表加载 THEN THE System SHALL 显示每条动态的发布者头像、昵称、内容、图片和发布时间
3. WHEN 动态列表超过20条 THEN THE System SHALL 支持分页或滚动加载
4. WHEN 用户下拉刷新 THEN THE System SHALL 获取最新的动态数据
5. WHEN 动态包含图片 THEN THE System SHALL 以缩略图形式展示，点击可查看大图

### 需求 4: 查看个人动态

**用户故事**: 作为用户，我想查看自己发布的所有动态，以便管理我的历史内容。

#### 验收标准

1. WHEN 用户点击"我的动态"按钮 THEN THE System SHALL 显示该用户发布的所有动态
2. WHEN 显示个人动态 THEN THE System SHALL 按发布时间倒序排列
3. WHEN 用户查看他人主页 THEN THE System SHALL 显示该用户的动态列表
4. THE System SHALL 在个人动态页面显示动态总数

### 需求 5: 点赞动态

**用户故事**: 作为用户，我想给好友的动态点赞，以便表达我的认可和支持。

#### 验收标准

1. WHEN 用户点击动态的点赞按钮 THEN THE System SHALL 记录点赞并更新点赞数量
2. WHEN 用户再次点击已点赞的动态 THEN THE System SHALL 取消点赞并减少点赞数量
3. WHEN 动态被点赞 THEN THE System SHALL 实时更新点赞图标状态（已赞/未赞）
4. WHEN 动态被点赞 THEN THE System SHALL 显示点赞用户列表（点击可查看）
5. WHEN 用户点赞动态 THEN THE System SHALL 通知动态发布者（如果不是本人）

### 需求 6: 评论动态

**用户故事**: 作为用户，我想评论好友的动态，以便进行互动交流。

#### 验收标准

1. WHEN 用户输入评论内容并提交 THEN THE System SHALL 保存评论并显示在动态下方
2. WHEN 用户输入的评论内容为空 THEN THE System SHALL 拒绝提交并提示用户
3. WHEN 用户输入的评论内容超过200字符 THEN THE System SHALL 拒绝提交并提示字数限制
4. WHEN 评论提交成功 THEN THE System SHALL 显示评论者昵称、内容和时间
5. WHEN 动态有新评论 THEN THE System SHALL 通知动态发布者
6. WHEN 显示评论列表 THEN THE System SHALL 按时间顺序排列（最早的在前）

### 需求 7: 删除动态

**用户故事**: 作为用户，我想删除自己发布的动态，以便管理我的内容。

#### 验收标准

1. WHEN 用户点击自己动态的删除按钮 THEN THE System SHALL 弹出确认对话框
2. WHEN 用户确认删除 THEN THE System SHALL 从数据库删除该动态及其所有点赞和评论
3. WHEN 用户确认删除 THEN THE System SHALL 从动态列表中移除该动态
4. WHEN 用户尝试删除他人动态 THEN THE System SHALL 不显示删除按钮
5. WHEN 动态包含图片 THEN THE System SHALL 同时删除服务器上的图片文件

### 需求 8: 删除评论

**用户故事**: 作为用户，我想删除自己的评论或我动态下的评论，以便管理内容。

#### 验收标准

1. WHEN 用户是评论作者 THEN THE System SHALL 显示删除按钮
2. WHEN 用户是动态发布者 THEN THE System SHALL 可以删除该动态下的任何评论
3. WHEN 用户点击删除评论 THEN THE System SHALL 弹出确认对话框
4. WHEN 用户确认删除评论 THEN THE System SHALL 从数据库删除该评论并更新显示
5. WHEN 其他用户无权限删除评论 THEN THE System SHALL 不显示删除按钮

### 需求 9: 数据持久化

**用户故事**: 作为系统管理员，我需要确保动态数据可靠存储，以便用户随时访问历史内容。

#### 验收标准

1. THE System SHALL 将所有动态数据存储在MySQL数据库中
2. THE System SHALL 将动态图片存储在服务器文件系统中
3. WHEN 数据库操作失败 THEN THE System SHALL 记录错误日志并提示用户
4. THE System SHALL 为动态表建立适当的索引以优化查询性能
5. THE System SHALL 定期备份动态数据

### 需求 10: 实时通知

**用户故事**: 作为用户，我想及时收到动态相关的通知，以便了解好友的互动。

#### 验收标准

1. WHEN 用户的动态被点赞 THEN THE System SHALL 发送通知给动态发布者
2. WHEN 用户的动态被评论 THEN THE System SHALL 发送通知给动态发布者
3. WHEN 用户在线 THEN THE System SHALL 实时推送通知
4. WHEN 用户离线 THEN THE System SHALL 保存通知待用户上线后显示
5. THE System SHALL 在通知中显示操作者昵称和动态内容摘要
