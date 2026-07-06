// File: filereader.cpp
#include "filereader.h"
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
FileReader::FileReader(QObject *parent) : QObject(parent) {}


QString FileReader::readTextFile(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        qDebug( "Không thể mở file: ");

    QTextStream in(&file);

    return in.readAll();
}
QString FileReader::getFileName(const QString &filePath){
    QFileInfo fileInfo(filePath);
    return fileInfo.fileName();
}