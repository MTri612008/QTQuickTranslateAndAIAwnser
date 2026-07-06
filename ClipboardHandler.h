#pragma once
#include <QObject>
#include <QClipboard>
#include <QGuiApplication>
class ClipboardHandler : public QObject {
    Q_OBJECT

public:
    explicit ClipboardHandler(QObject *parent = nullptr);
    Q_INVOKABLE QString text() const;
    Q_INVOKABLE void sendCtrV();




public slots:
    void triggerCopyAndCheck();

signals:
    void clipboardTextReady(const QString &text);

private:
    void sendCtrlC();
};