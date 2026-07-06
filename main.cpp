#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtWebEngineQuick/qtwebenginequickglobal.h>
#include <qwebengineurlscheme.h>
#include <QQmlContext>
#include <QStandardPaths>
#include <QWebEngineProfile>
#include <QWindowStateChangeEvent>
#include <QSystemTrayIcon>
#include "GlobalHotkeyFilter.h"
#include <QMenu>
#include <QAction>
#include <QIcon>
#include <QQuickWindow>

#include <QQuickImageProvider>
#include <QScreen>
#include <QClipboard>
#include <QPainter>
#include <QBuffer>
#include <QQuickView>

#include <QFile>
#include <QImage>
#include "filereader.h"
#include <QAbstractNativeEventFilter>
#include "KeyboardHandler.h"
#include <QTimer>
#include <QClipboard>
#include "MouseHook.h"
#include "ClipboardHandler.h"
#include "getWin.h"

#ifdef _WIN32
#include <windows.h>
#endif

class ScreenshotProvider : public QQuickImageProvider {

public:
    QPixmap fullScreenImage;

    ScreenshotProvider() : QQuickImageProvider(QQuickImageProvider::Pixmap) {}

    QPixmap requestPixmap(const QString&, QSize*, const QSize&) override {
        return fullScreenImage;
    }
};

static ScreenshotProvider *screenshotProvider = nullptr;

class CaptureBackend : public QObject {

    Q_OBJECT
public:
    Q_INVOKABLE void cropSelection(int x, int y, int w, int h) {
        if (!screenshotProvider) return;
        double devicePixelRatio = QGuiApplication::primaryScreen()->devicePixelRatio();
        QPixmap cropped = screenshotProvider->fullScreenImage.copy(x*devicePixelRatio, y*devicePixelRatio, w*devicePixelRatio, h*devicePixelRatio);
        QGuiApplication::clipboard()->setPixmap(cropped);
        qDebug() << "Copied cropped image to clipboard!";

    }
};


int main(int argc, char *argv[])
{
    try{



        QWebEngineUrlScheme qrcScheme(QByteArrayLiteral("qrc"));

        QGuiApplication app(argc, argv);
        QQmlApplicationEngine engine;



        QtWebEngineQuick::initialize();


        // 👈 Chuyển sang chế độ Maximized

        KeyboardHandler keyboardHandler;

        getWin getwin;
        CaptureBackend capture;
        MouseHook mouseHook;
        ClipboardHandler clipboardHandler;
        mouseHook.start();
        QObject::connect(&mouseHook, &MouseHook::middleClicked,[&clipboardHandler, &getwin,&engine]{
            clipboardHandler.triggerCopyAndCheck();
            //chup man hinh


            //check clipboard  text
            QString previous = QGuiApplication::clipboard()->text();


            QTimer::singleShot(150, [previous,&getwin,&engine]() {
                QString current = QGuiApplication::clipboard()->text();

                // 4. Nếu khác với trước → emit
                if (!current.trimmed().isEmpty() && current != previous) {
                    qDebug() << "clipboard: "<<current;
                    getwin.setTWinVisibility();
                }else{
                    QScreen *screen = QGuiApplication::primaryScreen();
                    QPixmap full = screen->grabWindow(0);
                    screenshotProvider = new ScreenshotProvider();
                    screenshotProvider->fullScreenImage=full;
                    engine.addImageProvider("capture", screenshotProvider);
                    getwin.setSnipWinVisibility();
                }

            });
        });



        GlobalHotkeyFilter* hotkeyFilter = new GlobalHotkeyFilter(&engine);


        app.installNativeEventFilter(hotkeyFilter); // Cài đặt filter
        hotkeyFilter->registerGlobalHotkeys();
        QObject::connect(hotkeyFilter, &GlobalHotkeyFilter::hotkeyPressed, [&getwin] {
            getwin.toggleWindowVisibility();
        });
        // Try to cast it to QQuickWindow

        engine.rootContext()->setContextProperty("keyboardHandler", &keyboardHandler);
        engine.rootContext()->setContextProperty("AppBridge",&getwin);
        engine.rootContext()->setContextProperty("clipBoardHandler",&clipboardHandler);
        engine.rootContext()->setContextProperty("capture",&capture);
        engine.rootContext()->setContextProperty("mousehook",&mouseHook);

        QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
        QCoreApplication::setOrganizationName("MyApp");
        QCoreApplication::setApplicationName("MyBrowser");
        QWebEngineProfile::defaultProfile()->setHttpUserAgent("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/137.0.0.0 Safari/537.36");
        FileReader* fileReader = new FileReader(&engine);
        engine.rootContext()->setContextProperty("fileReader", fileReader);

        QObject::connect(
            &engine,
            &QQmlApplicationEngine::objectCreationFailed,
            &app,
            []() { QCoreApplication::exit(-1); },
            Qt::QueuedConnection);
        engine.load(QUrl::fromLocalFile("Main.qml"));

        if (engine.rootObjects().isEmpty())
            return -1;


        // Đăng ký hotkey


        return app.exec();
    }catch(const std::exception& e){}

}
#include "main.moc"