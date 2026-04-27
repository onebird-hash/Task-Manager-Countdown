#include "mymenu.h"
#include "ui_mymenu.h"
#include <QPushButton>
#include <QToolBar>
#include <QToolButton>
MyMenu::MyMenu(QWidget *parent) :
    CFrameLessWidgetBase(parent),
    ui(new Ui::MyMenu)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
}

MyMenu::~MyMenu()
{
    delete ui;
}
