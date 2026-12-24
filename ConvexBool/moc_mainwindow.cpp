                                                                             
                                                        
  
                                                                 
  
                                                       
                                                                              

#include <memory>
#include "mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[10];
    char stringdata0[143];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10),                
QT_MOC_LITERAL(1, 11, 20),                          
QT_MOC_LITERAL(2, 32, 0),      
QT_MOC_LITERAL(3, 33, 19),                         
QT_MOC_LITERAL(4, 53, 22),                            
QT_MOC_LITERAL(5, 76, 7),             
QT_MOC_LITERAL(6, 84, 18),                        
QT_MOC_LITERAL(7, 103, 17),                       
QT_MOC_LITERAL(8, 121, 16),                      
QT_MOC_LITERAL(9, 138, 4)          

    },
    "MainWindow\0on_btnFinish_clicked\0\0"
    "on_btnClear_clicked\0on_rbIntersect_toggled\0"
    "checked\0on_rbUnion_toggled\0on_rbDiff_toggled\0"
    "updateStageLabel\0text"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

            
       8,                  
       0,                   
       0,    0,             
       6,   14,           
       0,    0,              
       0,    0,              
       0,    0,                
       0,               
       0,                     

                                             
       1,    0,   44,    2, 0x08              ,
       3,    0,   45,    2, 0x08              ,
       4,    1,   46,    2, 0x08              ,
       6,    1,   49,    2, 0x08              ,
       7,    1,   52,    2, 0x08              ,
       8,    1,   55,    2, 0x08              ,

                     
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::QString,    9,

       0              
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_btnFinish_clicked(); break;
        case 1: _t->on_btnClear_clicked(); break;
        case 2: _t->on_rbIntersect_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->on_rbUnion_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->on_rbDiff_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->updateStageLabel((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_MainWindow.data,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
