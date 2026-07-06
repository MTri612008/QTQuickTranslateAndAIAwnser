#pragma once

#include <QObject>
#include <QAbstractNativeEventFilter>

#ifdef _WIN32
#include <windows.h>
#endif

class GlobalHotkeyFilter : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT

public:
    explicit GlobalHotkeyFilter(QObject* parent = nullptr);

    bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override;
    void registerGlobalHotkeys();
    void unregisterGlobalHotkeys();

signals:
    void hotkeyPressed();
};