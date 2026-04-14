/****************************************************************************
** Meta object code from reading C++ file 'tcpkernel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../Kernel/tcpkernel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'tcpkernel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TCPkernel_t {
    QByteArrayData data[20];
    char stringdata0[375];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TCPkernel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TCPkernel_t qt_meta_stringdata_TCPkernel = {
    {
QT_MOC_LITERAL(0, 0, 9), // "TCPkernel"
QT_MOC_LITERAL(1, 10, 16), // "signal_registers"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 16), // "STRU_REGISTERRS*"
QT_MOC_LITERAL(4, 45, 14), // "signal_loginrs"
QT_MOC_LITERAL(5, 60, 13), // "STRU_LOGINRS*"
QT_MOC_LITERAL(6, 74, 20), // "signal_getfilelistrs"
QT_MOC_LITERAL(7, 95, 19), // "STRU_GETFILELISTRS*"
QT_MOC_LITERAL(8, 115, 23), // "signal_uploadfileinfors"
QT_MOC_LITERAL(9, 139, 22), // "STRU_UPLOADFILEINFORS*"
QT_MOC_LITERAL(10, 162, 19), // "signal_deletefilers"
QT_MOC_LITERAL(11, 182, 18), // "STRU_DELETEFILERS*"
QT_MOC_LITERAL(12, 201, 25), // "signal_downloadfileinfors"
QT_MOC_LITERAL(13, 227, 24), // "STRU_DOWNLOADFILEINFORS*"
QT_MOC_LITERAL(14, 252, 26), // "signal_downloadfileblockrs"
QT_MOC_LITERAL(15, 279, 25), // "STRU_DOWNLOADFILEBLOCKRS*"
QT_MOC_LITERAL(16, 305, 18), // "signal_sharefilers"
QT_MOC_LITERAL(17, 324, 17), // "STRU_SHAREFILERS*"
QT_MOC_LITERAL(18, 342, 16), // "signal_getfilers"
QT_MOC_LITERAL(19, 359, 15) // "STRU_GETFILERS*"

    },
    "TCPkernel\0signal_registers\0\0"
    "STRU_REGISTERRS*\0signal_loginrs\0"
    "STRU_LOGINRS*\0signal_getfilelistrs\0"
    "STRU_GETFILELISTRS*\0signal_uploadfileinfors\0"
    "STRU_UPLOADFILEINFORS*\0signal_deletefilers\0"
    "STRU_DELETEFILERS*\0signal_downloadfileinfors\0"
    "STRU_DOWNLOADFILEINFORS*\0"
    "signal_downloadfileblockrs\0"
    "STRU_DOWNLOADFILEBLOCKRS*\0signal_sharefilers\0"
    "STRU_SHAREFILERS*\0signal_getfilers\0"
    "STRU_GETFILERS*"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TCPkernel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       4,    1,   62,    2, 0x06 /* Public */,
       6,    1,   65,    2, 0x06 /* Public */,
       8,    1,   68,    2, 0x06 /* Public */,
      10,    1,   71,    2, 0x06 /* Public */,
      12,    1,   74,    2, 0x06 /* Public */,
      14,    1,   77,    2, 0x06 /* Public */,
      16,    1,   80,    2, 0x06 /* Public */,
      18,    1,   83,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    2,
    QMetaType::Void, 0x80000000 | 5,    2,
    QMetaType::Void, 0x80000000 | 7,    2,
    QMetaType::Void, 0x80000000 | 9,    2,
    QMetaType::Void, 0x80000000 | 11,    2,
    QMetaType::Void, 0x80000000 | 13,    2,
    QMetaType::Void, 0x80000000 | 15,    2,
    QMetaType::Void, 0x80000000 | 17,    2,
    QMetaType::Void, 0x80000000 | 19,    2,

       0        // eod
};

void TCPkernel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TCPkernel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->signal_registers((*reinterpret_cast< STRU_REGISTERRS*(*)>(_a[1]))); break;
        case 1: _t->signal_loginrs((*reinterpret_cast< STRU_LOGINRS*(*)>(_a[1]))); break;
        case 2: _t->signal_getfilelistrs((*reinterpret_cast< STRU_GETFILELISTRS*(*)>(_a[1]))); break;
        case 3: _t->signal_uploadfileinfors((*reinterpret_cast< STRU_UPLOADFILEINFORS*(*)>(_a[1]))); break;
        case 4: _t->signal_deletefilers((*reinterpret_cast< STRU_DELETEFILERS*(*)>(_a[1]))); break;
        case 5: _t->signal_downloadfileinfors((*reinterpret_cast< STRU_DOWNLOADFILEINFORS*(*)>(_a[1]))); break;
        case 6: _t->signal_downloadfileblockrs((*reinterpret_cast< STRU_DOWNLOADFILEBLOCKRS*(*)>(_a[1]))); break;
        case 7: _t->signal_sharefilers((*reinterpret_cast< STRU_SHAREFILERS*(*)>(_a[1]))); break;
        case 8: _t->signal_getfilers((*reinterpret_cast< STRU_GETFILERS*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TCPkernel::*)(STRU_REGISTERRS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_registers)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_LOGINRS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_loginrs)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_GETFILELISTRS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_getfilelistrs)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_UPLOADFILEINFORS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_uploadfileinfors)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_DELETEFILERS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_deletefilers)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_DOWNLOADFILEINFORS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_downloadfileinfors)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_DOWNLOADFILEBLOCKRS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_downloadfileblockrs)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_SHAREFILERS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_sharefilers)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (TCPkernel::*)(STRU_GETFILERS * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPkernel::signal_getfilers)) {
                *result = 8;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TCPkernel::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_TCPkernel.data,
    qt_meta_data_TCPkernel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TCPkernel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TCPkernel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TCPkernel.stringdata0))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "IKernel"))
        return static_cast< IKernel*>(this);
    return QObject::qt_metacast(_clname);
}

int TCPkernel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void TCPkernel::signal_registers(STRU_REGISTERRS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void TCPkernel::signal_loginrs(STRU_LOGINRS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void TCPkernel::signal_getfilelistrs(STRU_GETFILELISTRS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void TCPkernel::signal_uploadfileinfors(STRU_UPLOADFILEINFORS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void TCPkernel::signal_deletefilers(STRU_DELETEFILERS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void TCPkernel::signal_downloadfileinfors(STRU_DOWNLOADFILEINFORS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void TCPkernel::signal_downloadfileblockrs(STRU_DOWNLOADFILEBLOCKRS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void TCPkernel::signal_sharefilers(STRU_SHAREFILERS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void TCPkernel::signal_getfilers(STRU_GETFILERS * _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
