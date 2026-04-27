#ifndef EXIT_UI_H
#define EXIT_UI_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class MyExit;
}

class MyExit : public QDialog
{
    Q_OBJECT

public:
    explicit MyExit(QWidget *parent = nullptr);
    ~MyExit();

private:
    Ui::MyExit *ui;
signals:
    void sendMin();
    void sendExit();
};

#endif // EXIT_UI_H
