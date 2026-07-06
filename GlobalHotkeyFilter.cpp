#include "GlobalHotkeyFilter.h"
#include <QDebug>

GlobalHotkeyFilter::GlobalHotkeyFilter(QObject* parent)
    : QObject(parent)
{}

bool GlobalHotkeyFilter::nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result)
{
    if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG") {
        MSG* msg = static_cast<MSG*>(message);
        if (msg->message == WM_HOTKEY) {
            if (msg->wParam == 1) {
                emit hotkeyPressed();
                qDebug("dit con me may");
                return true;
            }
        }
    }
    return false;
}

void GlobalHotkeyFilter::registerGlobalHotkeys()
{
    RegisterHotKey(NULL, 1,MOD_ALT, VK_SPACE);
    qDebug() << "Global hotkey registered.";
}

void GlobalHotkeyFilter::unregisterGlobalHotkeys()
{
    UnregisterHotKey(NULL, 1);
    qDebug() << "Global hotkey unregistered.";
}