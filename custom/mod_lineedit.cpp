#include "mod_lineedit.h"

Mod_LineEdit::Mod_LineEdit(QWidget *parent) : QLineEdit(parent)
{
    this->setReadOnly(true);
    this->setAlignment(Qt::AlignHCenter);
    this->setFocusPolicy(Qt::StrongFocus);
    this->setContextMenuPolicy(Qt::NoContextMenu);
    this->setPlaceholderText("Ctrl、Shift、Alt");
}

void Mod_LineEdit::focusInEvent(QFocusEvent *e)
{
    MyStyle(true);
    //将焦点事件交给父类处理
    QLineEdit::focusInEvent(e);
}

void Mod_LineEdit::focusOutEvent(QFocusEvent *e)
{
    MyStyle(false);
    QLineEdit::focusOutEvent(e);
}

void Mod_LineEdit::MyStyle(bool Focus)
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


QString Mod_LineEdit::toString(int key)
{
    switch(key)
    {
        case Qt::Key_Shift:     return "Shift";
        case Qt::Key_Control:   return "Ctrl";
        case Qt::Key_Alt:       return "Alt";
    default:    return "Ctrl";
    }
}

void Mod_LineEdit::keyPressEvent(QKeyEvent *ev)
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
    QString word2 = toString(key);
    if(!word2.isEmpty())
        this->setText(word2);
}
