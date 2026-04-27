#ifndef SET_UI_H
#define SET_UI_H

#include <QWidget>
#include <QDialog>
#include <QRadioButton>
#include <QButtonGroup>
#include "u_pic.h"

namespace Ui {
class set_UI;
}

class set_UI : public QDialog
{
    Q_OBJECT

public:
    explicit set_UI(QWidget *parent = nullptr);
    ~set_UI();

protected:
    void chenkWord1();
    void chenkWord2();
    void chenkWord3();
    QString setKeySequence();
    void setRadioGroup();
    void saveMenuColor(QAbstractButton* button);
    void saveAll();
private:
    Ui::set_UI *ui;
    //只是声明了指针，而没有给指针初值
    QButtonGroup *radioGroup;
    QString MenuColor;
    QString picturePath;
signals:
    void sendName(QString name);
    void sendWord(QString word);
    void sendPixmap(QPixmap &map);
    void sendKey(QKeySequence key);
    void sendColor(QString color);
private slots:
    void receivePath(QString path);
};

#endif // SET_UI_H
