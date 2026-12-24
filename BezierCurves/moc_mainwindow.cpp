                                                                             
                                                        
  
                                                                 
  
                                                       
                                                                              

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
    char stringdata0[157];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10),                
QT_MOC_LITERAL(1, 11, 18),                        
QT_MOC_LITERAL(2, 30, 0),      
QT_MOC_LITERAL(3, 31, 7),             
QT_MOC_LITERAL(4, 39, 19),                         
QT_MOC_LITERAL(5, 59, 21),                           
QT_MOC_LITERAL(6, 81, 25),                               
QT_MOC_LITERAL(7, 107, 23),                             
QT_MOC_LITERAL(8, 131, 5),           
QT_MOC_LITERAL(9, 137, 19)                         

    },
    "MainWindow\0on_chkQuad_toggled\0\0checked\0"
    "on_chkCubic_toggled\0on_chkGeneral_toggled\0"
    "on_chkDeCasteljau_toggled\0"
    "on_sliderT_valueChanged\0value\0"
    "on_btnClear_clicked"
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

                                             
       1,    1,   44,    2, 0x08              ,
       4,    1,   47,    2, 0x08              ,
       5,    1,   50,    2, 0x08              ,
       6,    1,   53,    2, 0x08              ,
       7,    1,   56,    2, 0x08              ,
       9,    0,   59,    2, 0x08              ,

                     
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void,

       0              
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_chkQuad_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 1: _t->on_chkCubic_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 2: _t->on_chkGeneral_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->on_chkDeCasteljau_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->on_sliderT_valueChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 5: _t->on_btnClear_clicked(); break;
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
