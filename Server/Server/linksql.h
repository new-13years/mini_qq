#ifndef LINKSQL_H
#define LINKSQL_H
#include<QtSql>
#include <QObject>
#include <QMutex>

class LinkSQL : public QObject
{
    Q_OBJECT
public:
    explicit LinkSQL(QObject *parent = nullptr);

private:
    QSqlDatabase sql;

private:
    static QSqlDatabase createConnection();

public:
    int selectuser(QString username,QString password);
    int selectuserbyname(QString username);
    QString selectname(int id);
    QString selecticon(int id);
    bool usernameExists(QString username);
    int insertuser(QString name,QString password);
    void updateinformation(int id,QString name,QString path);
    void updatenameonly(int id,QString name);
    void selectfriend(int id);
    void addfriend(int userid, int friendid);
    void insertgroupchat(int id);
    void addmember(QList<int>list,int id);
    bool isgroupchat(int id);
    void selectgroupmembers(int groupchatid);
    int friendcount(int id);
    
    // ==================== 朋友圈相关方法 ====================
    
    /**
     * @brief 插入新动态
     * @param userId 发布者ID
     * @param content 动态内容
     * @param imageCount 图片数量
     * @return 新动态的ID，失败返回0
     */
    int insertMoment(int userId, QString content, int imageCount);
    
    /**
     * @brief 获取用户自己的动态列表
     * @param userId 用户ID
     * @param page 页码（从1开始）
     * @param pageSize 每页数量
     */
    void getMomentList(int userId, int page, int pageSize);
    
    /**
     * @brief 获取好友动态列表（包括自己）
     * @param userId 用户ID
     * @param page 页码（从1开始）
     * @param pageSize 每页数量
     */
    void getFriendMoments(int userId, int page, int pageSize);
    
    /**
     * @brief 删除动态
     * @param momentId 动态ID
     * @param userId 用户ID（只能删除自己的动态）
     * @return 是否成功
     */
    bool deleteMoment(int momentId, int userId);
    
    /**
     * @brief 点赞动态
     * @param momentId 动态ID
     * @param userId 用户ID
     * @return 是否成功
     */
    bool likeMoment(int momentId, int userId);
    
    /**
     * @brief 取消点赞
     * @param momentId 动态ID
     * @param userId 用户ID
     * @return 是否成功
     */
    bool unlikeMoment(int momentId, int userId);
    
    /**
     * @brief 检查是否已点赞
     * @param momentId 动态ID
     * @param userId 用户ID
     * @return 是否已点赞
     */
    bool isLiked(int momentId, int userId);
    
    /**
     * @brief 获取点赞数
     * @param momentId 动态ID
     * @return 点赞数量
     */
    int getLikeCount(int momentId);
    
    /**
     * @brief 插入评论
     * @param momentId 动态ID
     * @param userId 评论者ID
     * @param content 评论内容
     * @param replyToUserId 回复的用户ID（0表示不是回复）
     * @return 新评论的ID，失败返回0
     */
    int insertComment(int momentId, int userId, QString content, int replyToUserId);
    
    /**
     * @brief 删除评论
     * @param commentId 评论ID
     * @param userId 用户ID（可以删除自己的评论或自己动态下的评论）
     * @param momentId 动态ID
     * @return 是否成功
     */
    bool deleteComment(int commentId, int userId, int momentId);
    
    /**
     * @brief 获取评论列表
     * @param momentId 动态ID
     */
    void getComments(int momentId);
    
    /**
     * @brief 获取评论数量
     * @param momentId 动态ID
     * @return 评论数量
     */
    int getCommentCount(int momentId);
    
    // 朋友圈图片相关方法
    
    /**
     * @brief 插入图片记录
     * @param momentId 动态ID
     * @param imagePath 图片存储路径
     * @param order 图片顺序
     * @param width 图片宽度
     * @param height 图片高度
     * @param fileSize 文件大小
     * @return 新插入的图片ID，失败返回0
     */
    int insertMomentImage(int momentId, QString imagePath, int order, 
                          int width, int height, int fileSize);
    
    /**
     * @brief 获取动态的图片列表
     * @param momentId 动态ID
     * 
     * 通过momentImageData信号发送每张图片的信息
     */
    void getMomentImages(int momentId);
    
    /**
     * @brief 删除动态的所有图片记录
     * @param momentId 动态ID
     * @return 删除成功返回true
     */
    bool deleteMomentImages(int momentId);

signals:
    void frienddata(int friendid);
    void createtableok();
    void groupmembersid(int groupchatid,int groupmemberid);
    void friendok();
    
    /**
     * @brief 动态数据信号
     * 查询动态列表时，每条动态都会触发此信号
     */
    void momentData(int momentId, int userId, QString username, QString userIcon,
                   QString content, int imageCount, int likeCount, int commentCount,
                   QString createdAt, bool isLiked);
    
    /**
     * @brief 评论数据信号
     * 查询评论列表时，每条评论都会触发此信号
     */
    void commentData(int commentId, int userId, QString username, QString content,
                    int replyToUserId, QString replyToUsername, QString createdAt);
    
    /**
     * @brief 图片数据信号
     * 查询图片列表时，每张图片都会触发此信号
     */
    void momentImageData(int imageId, int momentId, QString imagePath, 
                        int order, int width, int height);
};

#endif // LINKSQL_H
