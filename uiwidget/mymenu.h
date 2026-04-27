#ifndef MYMENU_H
#define MYMENU_H

#include <QWidget>
#include "cframelesswidgetbase.h"
namespace Ui {
class MyMenu;
}

class MyMenu : public CFrameLessWidgetBase
{
    Q_OBJECT

public:
    explicit MyMenu(QWidget *parent = nullptr);
    ~MyMenu();

private:
    Ui::MyMenu *ui;
};

#endif // MYMENU_H
