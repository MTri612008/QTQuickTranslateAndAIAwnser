#include "getWin.h"
#include <QDebug>
#include <QQuickWindow>

getWin::getWin(QObject *parent) : QObject(parent) {}

void getWin::setWindow(QObject* win) {
    qDebug() << "[setWindow] Nhận QObject*:" << win;

    m_window = qobject_cast<QQuickWindow*>(win);

}
//lenswin
void getWin::setlenswin(QObject* win){
    lens_win = qobject_cast<QQuickWindow*>(win);
}
void getWin::setlenswinvisi(){
    if (!lens_win) {
        qDebug() << "[toggleWindowVisibility] S_window là nullptr!";
        return;
    }


        lens_win->setVisible(true);
    lens_win->show();
    lens_win->raise();
    lens_win->requestActivate();

}
void getWin::quitlenswin(){
    lens_win->setVisible(false);
}

//snipwin
void getWin::snipWin(QObject *win){
    S_window= qobject_cast<QQuickWindow*>(win);
    if(S_window){
        qDebug() << "[setWindow] Gán thành công QQuickWindow*" << T_window;
    } else {
        qDebug() << "[setWindow] Gán thất bại, không phải QQuickWindow";
    }
}
void getWin::setSnipWinVisibility(){
    if (!S_window) {
        qDebug() << "[toggleWindowVisibility] S_window là nullptr!";
        return;
    }

    if(!S_window->isVisible()){
        S_window->setVisible(true);
    }else{
        S_window->setVisible(false);
    }
}
void getWin::quitSnip(){
    S_window->setVisible(false);
}

//Transwin
void getWin::setTranslateWin(QObject* win){
    qDebug() << "[setWindow] Nhận QObject*:" << win;
    T_window = qobject_cast<QQuickWindow*>(win);

}
void getWin::setTWinVisibility(){

    if (!T_window) {
        qDebug() << "[toggleWindowVisibility] T_window là nullptr!";
        return;
    }
    if(!T_window->isVisible()){
        T_window->setVisible(true);
    }
}
void getWin::mainwinPosition(){

}
void getWin::toggleWindowVisibility() {


    QWindow::Visibility currentVisibility = m_window->visibility();
    qDebug() << "[toggleWindowVisibility] Trạng thái hiện tại:" << currentVisibility;



    if (currentVisibility == QWindow::Minimized) {
        qDebug() << "[toggleWindowVisibility] Đang bị thu nhỏ → sẽ hiện lại";

        m_window->showNormal();
        m_window->raise();
        m_window->requestActivate();

        HWND hwnd = reinterpret_cast<HWND>(m_window->winId());

    } else {
        qDebug() << "[toggleWindowVisibility] Cửa sổ đang bình thường → sẽ thu nhỏ";
        m_window->showMinimized();

    }
}