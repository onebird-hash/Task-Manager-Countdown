#ifndef NUM_LINEEDIT_H
#define NUM_LINEEDIT_H

#include <QWidget>
#include <QLineEdit>
#include <QMouseEvent>
#include <QString>
#include <QKeyEvent>
#include <QKeySequenceEdit>
class Num_LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit Num_LineEdit(QWidget *parent = nullptr);

protected:
    virtual void focusInEvent(QFocusEvent *e);
    virtual void focusOutEvent(QFocusEvent *e);
    virtual void keyPressEvent(QKeyEvent *ev);
    QString toString(int key);
private:
    QString str;
    void MyStyle(bool Focus);
signals:

};

#endif // NUM_LINEEDIT_H
