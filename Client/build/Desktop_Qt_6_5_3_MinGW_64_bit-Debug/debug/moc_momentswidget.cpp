/****************************************************************************
** Meta object code from reading C++ file 'momentswidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../momentswidget.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'momentswidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSMomentsWidgetENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSMomentsWidgetENDCLASS = QtMocHelpers::stringData(
    "MomentsWidget",
    "publishMoment",
    "",
    "userId",
    "content",
    "imageCount",
    "getMomentList",
    "page",
    "pageSize",
    "friendsOnly",
    "likeMoment",
    "momentId",
    "action",
    "commentMoment",
    "replyToUserId",
    "deleteMoment",
    "getComments",
    "commentData",
    "commentId",
    "username",
    "replyToUsername",
    "createdAt",
    "on_momentData",
    "userIcon",
    "likeCount",
    "commentCount",
    "isLiked",
    "on_publishMomentResult",
    "success",
    "on_likeMomentResult",
    "on_deleteMomentResult",
    "on_commentData",
    "on_publishButton_clicked",
    "on_refreshButton_clicked",
    "on_momentLikeClicked",
    "on_momentCommentClicked",
    "on_momentDeleteClicked",
    "showCommentDialog"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSMomentsWidgetENDCLASS_t {
    uint offsetsAndSizes[76];
    char stringdata0[14];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[7];
    char stringdata4[8];
    char stringdata5[11];
    char stringdata6[14];
    char stringdata7[5];
    char stringdata8[9];
    char stringdata9[12];
    char stringdata10[11];
    char stringdata11[9];
    char stringdata12[7];
    char stringdata13[14];
    char stringdata14[14];
    char stringdata15[13];
    char stringdata16[12];
    char stringdata17[12];
    char stringdata18[10];
    char stringdata19[9];
    char stringdata20[16];
    char stringdata21[10];
    char stringdata22[14];
    char stringdata23[9];
    char stringdata24[10];
    char stringdata25[13];
    char stringdata26[8];
    char stringdata27[23];
    char stringdata28[8];
    char stringdata29[20];
    char stringdata30[22];
    char stringdata31[15];
    char stringdata32[25];
    char stringdata33[25];
    char stringdata34[21];
    char stringdata35[24];
    char stringdata36[23];
    char stringdata37[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSMomentsWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSMomentsWidgetENDCLASS_t qt_meta_stringdata_CLASSMomentsWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 13),  // "MomentsWidget"
        QT_MOC_LITERAL(14, 13),  // "publishMoment"
        QT_MOC_LITERAL(28, 0),  // ""
        QT_MOC_LITERAL(29, 6),  // "userId"
        QT_MOC_LITERAL(36, 7),  // "content"
        QT_MOC_LITERAL(44, 10),  // "imageCount"
        QT_MOC_LITERAL(55, 13),  // "getMomentList"
        QT_MOC_LITERAL(69, 4),  // "page"
        QT_MOC_LITERAL(74, 8),  // "pageSize"
        QT_MOC_LITERAL(83, 11),  // "friendsOnly"
        QT_MOC_LITERAL(95, 10),  // "likeMoment"
        QT_MOC_LITERAL(106, 8),  // "momentId"
        QT_MOC_LITERAL(115, 6),  // "action"
        QT_MOC_LITERAL(122, 13),  // "commentMoment"
        QT_MOC_LITERAL(136, 13),  // "replyToUserId"
        QT_MOC_LITERAL(150, 12),  // "deleteMoment"
        QT_MOC_LITERAL(163, 11),  // "getComments"
        QT_MOC_LITERAL(175, 11),  // "commentData"
        QT_MOC_LITERAL(187, 9),  // "commentId"
        QT_MOC_LITERAL(197, 8),  // "username"
        QT_MOC_LITERAL(206, 15),  // "replyToUsername"
        QT_MOC_LITERAL(222, 9),  // "createdAt"
        QT_MOC_LITERAL(232, 13),  // "on_momentData"
        QT_MOC_LITERAL(246, 8),  // "userIcon"
        QT_MOC_LITERAL(255, 9),  // "likeCount"
        QT_MOC_LITERAL(265, 12),  // "commentCount"
        QT_MOC_LITERAL(278, 7),  // "isLiked"
        QT_MOC_LITERAL(286, 22),  // "on_publishMomentResult"
        QT_MOC_LITERAL(309, 7),  // "success"
        QT_MOC_LITERAL(317, 19),  // "on_likeMomentResult"
        QT_MOC_LITERAL(337, 21),  // "on_deleteMomentResult"
        QT_MOC_LITERAL(359, 14),  // "on_commentData"
        QT_MOC_LITERAL(374, 24),  // "on_publishButton_clicked"
        QT_MOC_LITERAL(399, 24),  // "on_refreshButton_clicked"
        QT_MOC_LITERAL(424, 20),  // "on_momentLikeClicked"
        QT_MOC_LITERAL(445, 23),  // "on_momentCommentClicked"
        QT_MOC_LITERAL(469, 22),  // "on_momentDeleteClicked"
        QT_MOC_LITERAL(492, 17)   // "showCommentDialog"
    },
    "MomentsWidget",
    "publishMoment",
    "",
    "userId",
    "content",
    "imageCount",
    "getMomentList",
    "page",
    "pageSize",
    "friendsOnly",
    "likeMoment",
    "momentId",
    "action",
    "commentMoment",
    "replyToUserId",
    "deleteMoment",
    "getComments",
    "commentData",
    "commentId",
    "username",
    "replyToUsername",
    "createdAt",
    "on_momentData",
    "userIcon",
    "likeCount",
    "commentCount",
    "isLiked",
    "on_publishMomentResult",
    "success",
    "on_likeMomentResult",
    "on_deleteMomentResult",
    "on_commentData",
    "on_publishButton_clicked",
    "on_refreshButton_clicked",
    "on_momentLikeClicked",
    "on_momentCommentClicked",
    "on_momentDeleteClicked",
    "showCommentDialog"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSMomentsWidgetENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    3,  122,    2, 0x06,    1 /* Public */,
       6,    4,  129,    2, 0x06,    5 /* Public */,
      10,    3,  138,    2, 0x06,   10 /* Public */,
      13,    4,  145,    2, 0x06,   14 /* Public */,
      15,    2,  154,    2, 0x06,   19 /* Public */,
      16,    1,  159,    2, 0x06,   22 /* Public */,
      17,    7,  162,    2, 0x06,   24 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      22,   10,  177,    2, 0x0a,   32 /* Public */,
      27,    2,  198,    2, 0x0a,   43 /* Public */,
      29,    4,  203,    2, 0x0a,   46 /* Public */,
      30,    2,  212,    2, 0x0a,   51 /* Public */,
      31,    7,  217,    2, 0x0a,   54 /* Public */,
      32,    0,  232,    2, 0x08,   62 /* Private */,
      33,    0,  233,    2, 0x08,   63 /* Private */,
      34,    2,  234,    2, 0x08,   64 /* Private */,
      35,    1,  239,    2, 0x08,   67 /* Private */,
      36,    1,  242,    2, 0x08,   69 /* Private */,
      37,    1,  245,    2, 0x08,   71 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Int,    3,    4,    5,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::Bool,    3,    7,    8,    9,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString,   11,    3,   12,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString, QMetaType::Int,   11,    3,    4,   14,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   11,    3,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::Int, QMetaType::QString, QMetaType::QString,   18,    3,   19,    4,   14,   20,   21,

 // slots: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::QString, QMetaType::Bool,   11,    3,   19,   23,    4,    5,   24,   25,   21,   26,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int,   28,   11,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int, QMetaType::Int, QMetaType::Bool,   28,   11,   24,   26,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int,   28,   11,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::Int, QMetaType::QString, QMetaType::QString,   18,    3,   19,    4,   14,   20,   21,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Bool,   11,   26,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int,   11,

       0        // eod
};

Q_CONSTINIT const QMetaObject MomentsWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSMomentsWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSMomentsWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSMomentsWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MomentsWidget, std::true_type>,
        // method 'publishMoment'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'getMomentList'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'likeMoment'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'commentMoment'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'deleteMoment'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'getComments'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'commentData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'on_momentData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_publishMomentResult'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_likeMomentResult'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_deleteMomentResult'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_commentData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'on_publishButton_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_refreshButton_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_momentLikeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_momentCommentClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_momentDeleteClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'showCommentDialog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>
    >,
    nullptr
} };

void MomentsWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MomentsWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->publishMoment((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3]))); break;
        case 1: _t->getMomentList((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[4]))); break;
        case 2: _t->likeMoment((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3]))); break;
        case 3: _t->commentMoment((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[4]))); break;
        case 4: _t->deleteMoment((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 5: _t->getComments((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->commentData((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[6])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[7]))); break;
        case 7: _t->on_momentData((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[6])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[7])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[8])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[9])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[10]))); break;
        case 8: _t->on_publishMomentResult((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 9: _t->on_likeMomentResult((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[4]))); break;
        case 10: _t->on_deleteMomentResult((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 11: _t->on_commentData((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[6])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[7]))); break;
        case 12: _t->on_publishButton_clicked(); break;
        case 13: _t->on_refreshButton_clicked(); break;
        case 14: _t->on_momentLikeClicked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 15: _t->on_momentCommentClicked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->on_momentDeleteClicked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->showCommentDialog((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (MomentsWidget::*)(int , QString , int );
            if (_t _q_method = &MomentsWidget::publishMoment; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int , int , int , bool );
            if (_t _q_method = &MomentsWidget::getMomentList; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int , int , QString );
            if (_t _q_method = &MomentsWidget::likeMoment; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int , int , QString , int );
            if (_t _q_method = &MomentsWidget::commentMoment; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int , int );
            if (_t _q_method = &MomentsWidget::deleteMoment; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int );
            if (_t _q_method = &MomentsWidget::getComments; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (MomentsWidget::*)(int , int , QString , QString , int , QString , QString );
            if (_t _q_method = &MomentsWidget::commentData; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
    }
}

const QMetaObject *MomentsWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MomentsWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSMomentsWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MomentsWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 18;
    }
    return _id;
}

// SIGNAL 0
void MomentsWidget::publishMoment(int _t1, QString _t2, int _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void MomentsWidget::getMomentList(int _t1, int _t2, int _t3, bool _t4)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void MomentsWidget::likeMoment(int _t1, int _t2, QString _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MomentsWidget::commentMoment(int _t1, int _t2, QString _t3, int _t4)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void MomentsWidget::deleteMoment(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void MomentsWidget::getComments(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void MomentsWidget::commentData(int _t1, int _t2, QString _t3, QString _t4, int _t5, QString _t6, QString _t7)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t5))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t6))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t7))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
QT_WARNING_POP
