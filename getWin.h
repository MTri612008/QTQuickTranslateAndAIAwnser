#pragma once
#include <QObject>
#include <QString>
#include <QQuickWindow>
class getWin:public QObject {
    Q_OBJECT
public: explicit getWin(QObject *parent = nullptr);

    Q_INVOKABLE void setWindow(QObject* win); void toggleWindowVisibility();
    Q_INVOKABLE void setTranslateWin(QObject* win); void setTWinVisibility();
    Q_INVOKABLE void snipWin(QObject* win); void setSnipWinVisibility();
    Q_INVOKABLE void setlenswin(QObject* win);
    Q_INVOKABLE void setlenswinvisi();
    Q_INVOKABLE void quitlenswin();
    Q_INVOKABLE void quitSnip();
    Q_INVOKABLE void mainwinPosition();

private:
    QQuickWindow* m_window = nullptr;
    QQuickWindow* T_window = nullptr;
    QQuickWindow* S_window = nullptr;
    QQuickWindow* lens_win = nullptr;
};

