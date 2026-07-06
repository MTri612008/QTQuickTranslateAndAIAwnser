import QtQuick
import QtWebEngine
import QtQuick.Window
import QtQuick.Controls
import QtQuick.Controls.Material

import QtQuick.Layouts
Window {
    id: mainWindow
    objectName: "mainWindow"
    width: 400
    height: 820
    visible: true
    title: qsTr("BetterGptByTri")
    color: "#292a2c" // Màu nền Dark Theme gốc của bạn

    // Định vị trí sát rìa phải màn hình
    x: Screen.width - width
    y: (Screen.height - height) / 2

    property point startPoint: Qt.point(0, 0)
    property point endPoint: Qt.point(0, 0)
    property bool selecting: false
    property string clipboardText: ""

    Component.onCompleted: {
        AppBridge.setWindow(mainWindow)
    }

    flags: Qt.Window
         | Qt.WindowStaysOnTopHint
         | Qt.WindowTitleHint
         | Qt.WindowSystemMenuHint
         | Qt.WindowMinMaxButtonsHint
         | Qt.WindowCloseButtonHint

    // Component mẫu thiết kế Button theo style Windows 11 Fluent Design


    Column {
        anchors.fill: parent
        spacing: 0 // Đưa spacing về 0 để tối ưu không gian cho WebEngine

        // Thanh điều hướng chứa các button
        Row {
            id: rowLay
            spacing: 8 // Khoảng cách giữa các button vừa phải theo Fluent Design
            height: 52
            width: parent.width

            // Căn lề padding cho thanh Row đẹp hơn, không bị dính sát viền cửa sổ
            padding: 6
            topPadding: 8
            bottomPadding: 4

            // Button Gemini (Có Icon gốc không mất màu)
            Button {
                id: navToChatGem
                width: 46
                height: 40

                icon.source: "qrc:/Downloads/gemini.png"
                icon.color: "transparent"
                icon.width: 22
                icon.height: 22

                background: Rectangle {
                    radius: 6
                    color: navToChatGem.pressed ? "#33ffffff" : (navToChatGem.hovered ? "#1affffff" : "transparent")
                    border.color: navToChatGem.hovered ? "#26ffffff" : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 100 } }
                }

                onClicked: {
                    mainview.url = "https://gemini.google.com/"
                }
            }

            Button {
                id: navToClaude
                width: 46
                height: 40

                icon.source: "qrc:/Downloads/claude.png"
                icon.color: "transparent"
                icon.width: 22
                icon.height: 22

                background: Rectangle {
                    radius: 6
                    color: navToClaude.pressed ? "#33ffffff" : (navToClaude.hovered ? "#1affffff" : "transparent")
                    border.color: navToClaude.hovered ? "#26ffffff" : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 100 } }
                }

                onClicked: {
                    mainview.url = "https://claude.ai/login"
                }
            }

            Button {
                id: navToChatGpt
                width: 46
                height: 40

                icon.source: "qrc:/Downloads/chatgpt.png"
                icon.color: "transparent"
                icon.width: 22
                icon.height: 22

                background: Rectangle {
                    radius: 6
                    color: navToChatGpt.pressed ? "#33ffffff" : (navToChatGpt.hovered ? "#1affffff" : "transparent")
                    border.color: navToChatGpt.hovered ? "#26ffffff" : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 100 } }
                }

                onClicked: {
                    mainview.url = "https://chatgpt.com/"
                }
            }

            Button {
                id: navToGrok3
                width: 46
                height: 40

                icon.source: "qrc:/Downloads/grok.png"
                icon.color: "transparent"
                icon.width: 22
                icon.height: 22

                background: Rectangle {
                    radius: 6
                    color: navToGrok3.pressed ? "#33ffffff" : (navToGrok3.hovered ? "#1affffff" : "transparent")
                    border.color: navToGrok3.hovered ? "#26ffffff" : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 100 } }
                }

                onClicked: {
                    mainview.url = "https://grok.com/"
                }
            }

            Button {
                id: addFiles
                width: 46
                height: 40

                icon.source: "qrc:/Downloads/Files.png"
                icon.color: "transparent"
                icon.width: 22
                icon.height: 22

                background: Rectangle {
                    radius: 6
                    color: addFiles.pressed ? "#33ffffff" : (addFiles.hovered ? "#1affffff" : "transparent")
                    border.color: addFiles.hovered ? "#26ffffff" : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 100 } }
                }
                onClicked: {
                    fileDropArea.visible = true
                }
            }


        }

        // Vùng hiển thị WebEngine
        WebEngineView {
            id: mainview
            width: parent.width
            height: parent.height - rowLay.height
            url: "https://gemini.google.com/"
            profile: persistentProfile
        }

        WebEngineProfile {
            id: persistentProfile
            offTheRecord: false
            persistentCookiesPolicy: WebEngineProfile.ForcePersistentCookies
            persistentStoragePath: StandardPaths.writableLocation(StandardPaths.AppLocalDataLocation) + "/QtWebEngineData"
            storageName: "MyApplicationProfile"
        }
    }

    Window {
        id: snipping
        objectName: "snipping"
        visible: false
        flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool
        color: "#00000000"
        width: Screen.width
        height: Screen.height
        Component.onCompleted: {
            AppBridge.snipWin(snipping)
            AppBridge.setlenswin(lensWin)
        }
        onVisibleChanged: {
            if (visible) {
                screenshot.source = ""
                screenshot.source="image://capture/full"
            }
        }
        Image {
               id: screenshot
               anchors.fill: parent
               source: "image://capture/full"  // Sẽ được C++ cung cấp
           }

        Rectangle {
            id: selectionRect
            visible: selecting
            color: "#4488ccff"
            border.color: "#2288cc"
            border.width: 2
            x: Math.min(startPoint.x, endPoint.x)
            y: Math.min(startPoint.y, endPoint.y)
            width: Math.abs(startPoint.x - endPoint.x)
            height: Math.abs(startPoint.y - endPoint.y)
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                startPoint = Qt.point(mouse.x, mouse.y);
                endPoint = startPoint;
                selecting = true;
            }
            onPositionChanged: {
                if (selecting)
                    endPoint = Qt.point(mouse.x, mouse.y);
            }
            onReleased: {
                                let cropX = Math.min(startPoint.x, endPoint.x);
                                let cropY = Math.min(startPoint.y, endPoint.y);
                                let cropW = Math.abs(startPoint.x - endPoint.x);
                                let cropH = Math.abs(startPoint.y - endPoint.y);
                selecting = false;
                if(cropW > 5 && cropH >5){
                    capture.cropSelection(cropX, cropY, cropW, cropH);
                }
                AppBridge.setlenswinvisi()


                Qt.callLater(() => {

                                 AppBridge.quitSnip()
                                 lensjsRunner.start()
                                 sendctrv.start()



                })

            }
        }
        Timer{
            id:sendctrv
            interval: 500  // ms
            repeat: false
            onTriggered: {
            clipBoardHandler.sendCtrV()
            }
        }
    }
    Window{
    id:lensWin
    objectName: "lensWin"
    width: 1200
    height:500
    visible:true
    title:qsTr("gglens")
    x: (Screen.width  - width)/2
    y: 200

    Component.onCompleted: {
        AppBridge.setlenswin(lensWin)
       leftclickdelays.start()
        quitwin.start()
    }
    Timer{
    id:leftclickdelays
    interval: 600
    repeat: false
    onTriggered: {
        mousehook.leftclick(500,500)
    }
    }
    Timer{
    id:quitwin
    interval: 1000
    repeat: false
    onTriggered: {
        AppBridge.quitlenswin()
    }
    }
    onVisibleChanged: {
        // if (visible) {
        //     // Trì hoãn một chút để đảm bảo WebEngineView đã sẵn sàng
        //     lensjsRunner.restart()
        // }
    }

    Timer{
        id: lensjsRunner
        interval: 100  // ms
        repeat: false
        onTriggered: {
            let jscode = `
            document.querySelector('.etxtjc').click()
            document.querySelector('.f6GA0').focus()
            `
            lensview.runJavaScript(jscode)
        }

    }


    WebEngineView {
        id: lensview
        anchors.horizontalCenter: parent.horizontalCenter
        width: parent.width
        height: parent.height

        url: "https://www.google.com/"
        profile: persistentTransProfile3
    }

    WebEngineProfile {
                           id: persistentTransProfile3
                           offTheRecord: false

                           persistentCookiesPolicy: WebEngineProfile.ForcePersistentCookies
                           // Use a standard writable location for persistent data
                           persistentStoragePath: StandardPaths.writableLocation(StandardPaths.AppLocalDataLocation) + "/QtWebEngineData"
                           storageName: "MyApplicationProfile3"


                       }

    }
    Window {
        id: translateWin
        objectName: "translateWin"
        width: 400
        height: 400
        visible: false
        title: qsTr("TransWindow")


        Component.onCompleted: {
            AppBridge.setTranslateWin(translateWin)
        }

        onVisibleChanged: {
            if (visible) {
                // Trì hoãn một chút để đảm bảo WebEngineView đã sẵn sàng
                jsRunner.restart()
            }
        }


        Timer {
            id: jsRunner
            interval: 300  // ms
            repeat: false
            onTriggered: {

                clipboardText = clipBoardHandler.text()

                let jscode = `
                (function insertText(text) {
                                                    const el = document.querySelector('.n4sEPd');
                                                    if (!el) return;

                                                    el.focus();
                document.execCommand('selectAll', false, null);
                    document.execCommand('delete', false, null);

                                                    const lines = text.split("\\n");
                                                    const textval = document.querySelector('.er8xn').value

                                                        document.execCommand(" ");


                                                    for (let i = 0; i < lines.length; i++) {
                                                        document.execCommand("insertText", false, lines[i]);
                                                        if (i < lines.length - 1) {
                                                            document.execCommand("insertParagraph");
                                                        }
                                                    }

                                                    el.dispatchEvent(new Event('input', { bubbles: true }));
                                                })(${JSON.stringify(clipboardText)});

                `
                if(clipboardText!=""){
                 transview.runJavaScript(jscode)
                }


            }
        }

        WebEngineView {
            id: transview
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            height: parent.height

            url: "https://translate.google.com.vn/"
            profile: persistentTransProfile
        }

        WebEngineProfile {
                               id: persistentTransProfile
                               offTheRecord: false

                               persistentCookiesPolicy: WebEngineProfile.ForcePersistentCookies
                               // Use a standard writable location for persistent data
                               persistentStoragePath: StandardPaths.writableLocation(StandardPaths.AppLocalDataLocation) + "/QtWebEngineData"
                               storageName: "MyApplicationProfile2"


                           }
    }

    Window {
        id: fileDropArea
        width: 400
        height: 400
        visible: false
        title: qsTr("FileDrop")
        color: "#f5f5f5"

        Timer {
                id: delayTimer
                interval: 0   // chờ 300ms để đảm bảo WebView đã được focus
                repeat: false
                onTriggered: {
                    let fullPromptText = prompt.text + "\n\n" + fileText.text
                    let jsCode = `
                    var markdown = document.querySelectorAll('.markdown')
                    for(const el of markdown){
                        el.style.display='none'
                    }


                                (function insertText(text) {
                                    const el = document.querySelector('[contenteditable="true"]');
                                    if (!el) return;

                                    el.focus();
                                    el.innerHTML = '';

                                    const lines = text.split("\\n");

                                    for (let i = 0; i < lines.length; i++) {
                                        document.execCommand("insertText", false, lines[i]);
                                        if (i < lines.length - 1) {
                                            document.execCommand("insertParagraph");
                                        }
                                    }

                                    el.dispatchEvent(new Event('input', { bubbles: true }));
                                })(${JSON.stringify(fullPromptText)});

                    var markdown = document.querySelectorAll('.markdown')
                    for(const el of markdown){
                        el.style.display='block'
                    }

                            `;
                    mainview.runJavaScript(jsCode)
                }
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 10

            Row{
                width: parent.width
                 anchors.fill: parent
                TextField {
                    id: prompt
                    width: parent.width-sendPrompt.width
                    Layout.fillWidth: true
                    height: 40
                    placeholderText: "Enter something here..."
                    font.pixelSize: 16
                }
                Button{
                id:sendPrompt
                text:"Send"
                width: 80
                height: 40
                onClicked: {

                   // mainWindow.requestActivate()
                    // mainview.forceActiveFocus()
                   delayTimer.start()
                }
                }
            }


            Rectangle {
                id: dropZone
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 10
                border.width: 2
                border.color: fileDropLay.hovered ? "#007acc" : "#cccccc"
                color: fileDropLay.hovered ? "#e0f7ff" : "#ffffff"

                DropArea {
                    id: fileDropLay
                    anchors.fill: parent
                    property bool hovered: false

                    onEntered: hovered = true
                    onExited: hovered = false

                    onDropped: {
                        hovered = false;
                        let content
                        let saveContent = ""
                        let fileName
                         let fileNameList = ""
                        if (drop.urls.length > 0) {
                            for (var i = 0; i < drop.urls.length; i++) {
                                let rawUrl = drop.urls[i].toString()
                                let filePath = decodeURIComponent(rawUrl.replace("file:///", ""))
                                content = fileReader.readTextFile(filePath)
                                fileName = fileReader.getFileName(filePath)
                                saveContent += fileName + ":\n" + content + "\n\n"
                                fileNameList += "• " + fileName + "\n"
                            }

                            fileText.text = (fileText.text + "\n\n" + saveContent).replace("undefined", "")
                             fileNamesText.text =fileNamesText.text+ fileNameList
                            console.log(drop.urls)
                        }
                    }
                }

                Column {
                    anchors.centerIn: parent
                    spacing: 10
                    Text {
                        text: fileDropLay.hovered ? "Thả tệp vào đây..." : "Kéo tệp vào đây để đọc"
                        color: "#888888"
                        font.pixelSize: 16
                        horizontalAlignment: Text.AlignHCenter
                    }

                }
            }

            ScrollView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Rectangle {
                    width: parent.width
                    color: "#ffffff"
                    Text {
                        id: fileText
                        visible: false
                        text: ""
                        wrapMode: Text.Wrap
                        font.pixelSize: 14
                        anchors.margins: 10
                        anchors.fill: parent
                    }
                    Column{
                        id:textsCol
                        anchors.fill: parent
                            spacing: 10
                            padding: 10
                        Text {
                            id: textnormal
                            font.pixelSize: 14
                            text: qsTr(" 📁 Các tệp đã nhập:\n")
                        }
                        Text {
                               id: fileNamesText
                               text: ""
                               font.pixelSize: 14

                               color: "#555555"
                               wrapMode: Text.WordWrap
                           }

                    }




                }
            }
            Row{
            id:featureBtns
            Button{
            id:clearText
            text: 'clear'
            width: 80
            height: 50
            onClicked: {
                fileText.text=''
                fileNamesText.text=''
            }
            }
            Button{
            id:coppyTextBtn
            text: "Coppy"
            width: 80
            height: 50
            onClicked: {
                let fullPromptText
                fullPromptText = prompt.text+"\n\n"+fileText.text

            }
            }
            }

        }
    }
}
