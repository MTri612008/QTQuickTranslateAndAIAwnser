#pragma once

#include <QObject>
#include <QString>

class FileReader : public QObject {
    Q_OBJECT
public:
    explicit FileReader(QObject *parent = nullptr);

    Q_INVOKABLE QString readTextFile(const QString &filePath);
    Q_INVOKABLE QString getFileName(const QString &filePath);
};