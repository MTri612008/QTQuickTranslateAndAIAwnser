#pragma once

#include <QObject>
#include <windows.h>

class MouseHook : public QObject {
    Q_OBJECT
public:
    explicit MouseHook(QObject *parent = nullptr);
    ~MouseHook();
    Q_INVOKABLE void leftclick(int x,int y);

    void start();
    void stop();

signals:
    void middleClicked();

private:
    static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam);
    static HHOOK mouseHook;
    static MouseHook* instance;
};