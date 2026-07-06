// KeyboardHandler.h
#pragma once
#include <QObject>
#include <QVariant>

class KeyboardHandler : public QObject {
    Q_OBJECT
    Q_PROPERTY(QObject* window READ window WRITE setWindow NOTIFY windowChanged)

public:
    explicit KeyboardHandler(QObject *parent = nullptr) : QObject(parent), m_window(nullptr) {}

    QObject* window() const { return m_window; }

    void setWindow(QObject* win) {
        if (m_window != win) {
            m_window = win;
            emit windowChanged();
        }
    }

    Q_INVOKABLE void showWindow() {
        if (m_window) {
            qDebug() << "Window pointer valid. Invoking hide()";
            QMetaObject::invokeMethod(m_window, "hide");
        } else {
            qDebug() << "Window pointer is NULL!";
        }




    }

signals:
    void windowChanged();

private:
    QObject* m_window;
};