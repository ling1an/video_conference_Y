/****************************************************************************
** Meta object code from reading C++ file 'roomdialog.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.11)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../WeChat/roomdialog.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'roomdialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.11. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_RoomDialog_t {
    QByteArrayData data[34];
    char stringdata0[451];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_RoomDialog_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_RoomDialog_t qt_meta_stringdata_RoomDialog = {
    {
QT_MOC_LITERAL(0, 0, 10), // "RoomDialog"
QT_MOC_LITERAL(1, 11, 9), // "SIG_close"
QT_MOC_LITERAL(2, 21, 0), // ""
QT_MOC_LITERAL(3, 22, 14), // "SIG_AudioStart"
QT_MOC_LITERAL(4, 37, 14), // "SIG_AudioPause"
QT_MOC_LITERAL(5, 52, 14), // "SIG_VideoStart"
QT_MOC_LITERAL(6, 67, 14), // "SIG_VideoPause"
QT_MOC_LITERAL(7, 82, 15), // "SIG_ScreenStart"
QT_MOC_LITERAL(8, 98, 15), // "SIG_ScreenPause"
QT_MOC_LITERAL(9, 114, 12), // "slot_setInfo"
QT_MOC_LITERAL(10, 127, 6), // "roomid"
QT_MOC_LITERAL(11, 134, 16), // "slot_addUserShow"
QT_MOC_LITERAL(12, 151, 9), // "UserShow*"
QT_MOC_LITERAL(13, 161, 4), // "user"
QT_MOC_LITERAL(14, 166, 16), // "slot_refreshUser"
QT_MOC_LITERAL(15, 183, 2), // "id"
QT_MOC_LITERAL(16, 186, 7), // "QImage&"
QT_MOC_LITERAL(17, 194, 3), // "img"
QT_MOC_LITERAL(18, 198, 19), // "slot_removeUserShow"
QT_MOC_LITERAL(19, 218, 18), // "slot_setAudioCheck"
QT_MOC_LITERAL(20, 237, 5), // "check"
QT_MOC_LITERAL(21, 243, 18), // "slot_setVideoCheck"
QT_MOC_LITERAL(22, 262, 19), // "slot_setScreenCheck"
QT_MOC_LITERAL(23, 282, 18), // "slot_clearUserShow"
QT_MOC_LITERAL(24, 301, 16), // "slot_setBigEmgId"
QT_MOC_LITERAL(25, 318, 4), // "name"
QT_MOC_LITERAL(26, 323, 19), // "on_pb_close_clicked"
QT_MOC_LITERAL(27, 343, 18), // "on_pb_quit_clicked"
QT_MOC_LITERAL(28, 362, 10), // "closeEvent"
QT_MOC_LITERAL(29, 373, 12), // "QCloseEvent*"
QT_MOC_LITERAL(30, 386, 5), // "event"
QT_MOC_LITERAL(31, 392, 19), // "on_cb_audio_clicked"
QT_MOC_LITERAL(32, 412, 19), // "on_cb_video_clicked"
QT_MOC_LITERAL(33, 432, 18) // "on_cb_desk_clicked"

    },
    "RoomDialog\0SIG_close\0\0SIG_AudioStart\0"
    "SIG_AudioPause\0SIG_VideoStart\0"
    "SIG_VideoPause\0SIG_ScreenStart\0"
    "SIG_ScreenPause\0slot_setInfo\0roomid\0"
    "slot_addUserShow\0UserShow*\0user\0"
    "slot_refreshUser\0id\0QImage&\0img\0"
    "slot_removeUserShow\0slot_setAudioCheck\0"
    "check\0slot_setVideoCheck\0slot_setScreenCheck\0"
    "slot_clearUserShow\0slot_setBigEmgId\0"
    "name\0on_pb_close_clicked\0on_pb_quit_clicked\0"
    "closeEvent\0QCloseEvent*\0event\0"
    "on_cb_audio_clicked\0on_cb_video_clicked\0"
    "on_cb_desk_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_RoomDialog[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      23,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  129,    2, 0x06 /* Public */,
       3,    0,  130,    2, 0x06 /* Public */,
       4,    0,  131,    2, 0x06 /* Public */,
       5,    0,  132,    2, 0x06 /* Public */,
       6,    0,  133,    2, 0x06 /* Public */,
       7,    0,  134,    2, 0x06 /* Public */,
       8,    0,  135,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       9,    1,  136,    2, 0x0a /* Public */,
      11,    1,  139,    2, 0x0a /* Public */,
      14,    2,  142,    2, 0x0a /* Public */,
      18,    1,  147,    2, 0x0a /* Public */,
      18,    1,  150,    2, 0x0a /* Public */,
      19,    1,  153,    2, 0x0a /* Public */,
      21,    1,  156,    2, 0x0a /* Public */,
      22,    1,  159,    2, 0x0a /* Public */,
      23,    0,  162,    2, 0x0a /* Public */,
      24,    2,  163,    2, 0x0a /* Public */,
      26,    0,  168,    2, 0x08 /* Private */,
      27,    0,  169,    2, 0x08 /* Private */,
      28,    1,  170,    2, 0x08 /* Private */,
      31,    0,  173,    2, 0x08 /* Private */,
      32,    0,  174,    2, 0x08 /* Private */,
      33,    0,  175,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::Void, 0x80000000 | 12,   13,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 16,   15,   17,
    QMetaType::Void, 0x80000000 | 12,   13,
    QMetaType::Void, QMetaType::Int,   15,
    QMetaType::Void, QMetaType::Bool,   20,
    QMetaType::Void, QMetaType::Bool,   20,
    QMetaType::Void, QMetaType::Bool,   20,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   15,   25,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 29,   30,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void RoomDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<RoomDialog *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SIG_close(); break;
        case 1: _t->SIG_AudioStart(); break;
        case 2: _t->SIG_AudioPause(); break;
        case 3: _t->SIG_VideoStart(); break;
        case 4: _t->SIG_VideoPause(); break;
        case 5: _t->SIG_ScreenStart(); break;
        case 6: _t->SIG_ScreenPause(); break;
        case 7: _t->slot_setInfo((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 8: _t->slot_addUserShow((*reinterpret_cast< UserShow*(*)>(_a[1]))); break;
        case 9: _t->slot_refreshUser((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< QImage(*)>(_a[2]))); break;
        case 10: _t->slot_removeUserShow((*reinterpret_cast< UserShow*(*)>(_a[1]))); break;
        case 11: _t->slot_removeUserShow((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 12: _t->slot_setAudioCheck((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 13: _t->slot_setVideoCheck((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 14: _t->slot_setScreenCheck((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 15: _t->slot_clearUserShow(); break;
        case 16: _t->slot_setBigEmgId((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 17: _t->on_pb_close_clicked(); break;
        case 18: _t->on_pb_quit_clicked(); break;
        case 19: _t->closeEvent((*reinterpret_cast< QCloseEvent*(*)>(_a[1]))); break;
        case 20: _t->on_cb_audio_clicked(); break;
        case 21: _t->on_cb_video_clicked(); break;
        case 22: _t->on_cb_desk_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< UserShow* >(); break;
            }
            break;
        case 10:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< UserShow* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_close)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_AudioStart)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_AudioPause)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_VideoStart)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_VideoPause)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_ScreenStart)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (RoomDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RoomDialog::SIG_ScreenPause)) {
                *result = 6;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject RoomDialog::staticMetaObject = { {
    &QDialog::staticMetaObject,
    qt_meta_stringdata_RoomDialog.data,
    qt_meta_data_RoomDialog,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *RoomDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RoomDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_RoomDialog.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int RoomDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 23)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 23;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 23)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 23;
    }
    return _id;
}

// SIGNAL 0
void RoomDialog::SIG_close()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void RoomDialog::SIG_AudioStart()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void RoomDialog::SIG_AudioPause()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void RoomDialog::SIG_VideoStart()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void RoomDialog::SIG_VideoPause()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void RoomDialog::SIG_ScreenStart()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void RoomDialog::SIG_ScreenPause()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
