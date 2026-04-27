#ifndef USER_PICTURE_SAVE_H
#define USER_PICTURE_SAVE_H

#include <QObject>

class User_Picture_Save : public QObject
{
    Q_OBJECT
public:
    static User_Picture_Save& instance();
    QString savePath(const QString &path);
    QString currentPath() const;
    QPixmap currentPixmap() const;
protected:

private:
    explicit User_Picture_Save(QObject *parent = nullptr);
    QString getSavePath() const;
    QString getConfigFilePath() const;
    QString generateFileName() const;
    QString save_path;
signals:
    void sendChanged(QString& path);
};

#endif // USER_PICTURE_SAVE_H
