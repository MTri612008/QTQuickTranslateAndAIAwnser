#include "ClipboardHandler.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QTimer>
#include <windows.h>


ClipboardHandler::ClipboardHandler(QObject *parent) : QObject(parent) {}
QString ClipboardHandler::text()const{
    return  QGuiApplication::clipboard()->text();
}

void ClipboardHandler::triggerCopyAndCheck() {
    sendCtrlC();

    QTimer::singleShot(150, this, [this]() {
        QString text = QGuiApplication::clipboard()->text();
        if (!text.trimmed().isEmpty()) {
            emit clipboardTextReady(text);
        }
    });
}
void ClipboardHandler::sendCtrV(){
    keybd_event(VK_CONTROL, 0, 0, 0);
    keybd_event('V', 0, 0, 0);
    keybd_event('V', 0, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
     qDebug() << "DA GUI CTR V AAAAAAAAAAAAAAAAAAAAAA";
}

void ClipboardHandler::sendCtrlC() {
    keybd_event(VK_CONTROL, 0, 0, 0);
    keybd_event('C', 0, 0, 0);
    keybd_event('C', 0, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}