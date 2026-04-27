#ifndef USER_MASSAGE_H
#define USER_MASSAGE_H

#include <QObject>
#include <QStandardPaths>
#include <QDebug>
#include <QDir>
#include <QSettings>

class User_Massage : public QObject
{
    Q_OBJECT
public:
    static User_Massage& instance();
    QString getUserName() const;
    QString getUserSignature() const;
    QString getUserColor() const;
    void saveName(const QString &name);
    void saveSignature(const QString &signature);
    void saveColor(const QString &color);
    void save();
private:
    explicit User_Massage(QObject *parent = nullptr);
    QString getConfigFilePath() const;
    QString u_name;
    QString u_word;
    QString u_color;
signals:
    void sendName(QString &name);
    void sendSignature(QString &word);
    void sendColor(QString &color);
};

#endif // USER_MASSAGE_H
