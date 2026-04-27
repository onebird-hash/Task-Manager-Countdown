#include "num_lineedit.h"
#include <QDebug>

Num_LineEdit::Num_LineEdit(QWidget *parent) : QLineEdit(parent)
{
    //正常显示文字
    this->setEchoMode(QLineEdit::Normal);
    //将LineEdit设置为只读
    this->setReadOnly(true);
    //将水平位置居中
    this->setAlignment(Qt::AlignHCenter);
    //设置焦点事件，可以通过鼠标和Tab获得焦点
    this->setFocusPolicy(Qt::StrongFocus);
    // 禁用右键菜单
    this->setContextMenuPolicy(Qt::NoContextMenu);
    MyStyle(false);
}

void Num_LineEdit::focusInEvent(QFocusEvent *e)
{
    MyStyle(true);
    //将焦点事件交给父类处理
    QLineEdit::focusInEvent(e);
}

void Num_LineEdit::focusOutEvent(QFocusEvent *e)
{
    MyStyle(false);
    QLineEdit::focusOutEvent(e);
}

void Num_LineEdit::MyStyle(bool Focus)
{
    if(Focus)
    {
        setStyleSheet(
                    "QLineEdit {"
                    "   border: 2px solid #ffaa00;"
                    "   background-color: #fff0cc;"
                    "   font-weight: bold;"
                    "}"
                );
    }
    else
    {
        setStyleSheet(
                   "QLineEdit {"
                   "   border: 1px solid #cccccc;"
                   "   background-color: #ffffff;"
                   "   font-weight: normal;"
                   "}"
               );
    }
}

QString Num_LineEdit::toString(int key)
{
    switch(key)
    {
        case Qt::Key_Escape:    return "Esc";
        case Qt::Key_Tab:       return "Tab";
        case Qt::Key_Left:      return "Left";
        case Qt::Key_Up:        return "Up";
        case Qt::Key_Right:     return "Right";
        case Qt::Key_Down:      return "Down";
        case Qt::Key_Shift:     return "Shift";
        case Qt::Key_Control:   return "Ctrl";
        case Qt::Key_Alt:       return "Alt";
        case Qt::Key_F1:        return "F1";
        case Qt::Key_F2:        return "F2";
        case Qt::Key_F3:        return "F3";
        case Qt::Key_F4:        return "F4";
        case Qt::Key_F5:        return "F5";
        case Qt::Key_F6:        return "F6";
        case Qt::Key_F7:        return "F7";
        case Qt::Key_F8:        return "F8";
        case Qt::Key_F9:        return "F9";
        case Qt::Key_F10:       return "F10";
        case Qt::Key_F11:       return "F11";
        case Qt::Key_F12:       return "F12";
    default:    return "";
    }
}

void Num_LineEdit::keyPressEvent(QKeyEvent *ev)
{
    //按下删除键清空控件
    if(ev->key() == Qt::Key_Delete || ev->key() == Qt::Key_Backspace)
    {
        clear();
        emit textChanged("");
        ev->accept();
        return ;
    }
    //获取按键对应值
    int key = ev->key();
    //获取能直接被text()函数打印的按键
    QString word1 = ev->text();
    if(word1 >= "A" && word1 <= "Z")
        word1 = word1.toLower();
    QString word2 = toString(key);
    if(word1.isEmpty() && !word2.isEmpty())
        this->setText(word2);
    else if(!word1.isEmpty() && word2.isEmpty())
        this->setText(word1);
}
