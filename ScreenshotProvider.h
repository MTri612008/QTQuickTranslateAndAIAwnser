#pragma once
#include <QQuickImageProvider>
#include <QScreen>
#include <QClipboard>
#include <QPainter>
#include <QBuffer>
class ScreenshotProvider : public QQuickImageProvider {
public:
    QPixmap fullScreenImage;

    ScreenshotProvider() : QQuickImageProvider(QQuickImageProvider::Pixmap) {}

    QPixmap requestPixmap(const QString&, QSize*, const QSize&) override {
        return fullScreenImage;
    }
};

ScreenshotProvider *screenshotProvider = nullptr;