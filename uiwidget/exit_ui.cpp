#include "exit_ui.h"
#include "ui_exit_ui.h"
#include <QToolButton>
#include <QPushButton>
MyExit::MyExit(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MyExit)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    ui->off->setIcon(QIcon(":/icon/exit.png"));
    connect(ui->off, &QToolButton::released, this, &QWidget::close);
    connect(ui->Cancel, &QToolButton::released, this, &QWidget::close);
    connect(ui->Exit, &QPushButton::released,this, [=]()
    {
        emit sendExit();
        close();
    });
    connect(ui->Min, &QPushButton::released,this, [=]()
    {
        emit sendMin();
        close();
    });
}

MyExit::~MyExit()
{
    delete ui;
}
