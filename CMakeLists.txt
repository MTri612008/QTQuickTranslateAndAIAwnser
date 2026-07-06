cmake_minimum_required(VERSION 3.16)
# Vcpkg toolchain file phải khai báo trước project()
set(CMAKE_TOOLCHAIN_FILE "C:/Users/ACER/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
project(again)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
# Đường dẫn Qt (đổi nếu cần)
set(QT_ROOT "C:/Qt/6.8.3/msvc2022_64")

# Bật tự động xử lý Qt Meta-Object Compiler (MOC, UIC, RCC)


# Copy QML vào thư mục chạy
configure_file(${CMAKE_SOURCE_DIR}/Main.qml ${CMAKE_BINARY_DIR}/bin/Main.qml COPYONLY)
set(CMAKE_PREFIX_PATH "${QT_ROOT}/lib/cmake")
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Widgets  )

qt_standard_project_setup()
# Bao gồm thư mục header
include_directories(

    ${QT_ROOT}/include/QtCore
    ${QT_ROOT}/include/QtWidgets
    ${QT_ROOT}/include/QtGui
    ${QT_ROOT}/include/QtQml
    ${QT_ROOT}/include/QtQuick
        ${QT_ROOT}/include/QtQuick/6.8.3
        ${QT_ROOT}/include/QtQuick/6.8.3/QtQuick
    ${QT_ROOT}/include/QtQuickControls2
    ${QT_ROOT}/include/QtWebEngineCore
    ${QT_ROOT}/include/QtWebEngineQuick
    ${QT_ROOT}/include/QtWebEngineWidgets
)


# Link thư viện (DLL .lib)
link_directories(${QT_ROOT}/lib)

# Danh sách nguồn
set(SOURCES
    main.cpp
    ClipboardHandler.cpp
    ClipboardHandler.h
    GlobalHotkeyFilter.cpp
    GlobalHotkeyFilter.h
    KeyboardHandler.h
    MouseHook.cpp
    MouseHook.h
    ScreenshotProvider.h
    filereader.cpp
    filereader.h
    getWin.cpp
    getWin.h

)
# Tạo file moc thủ công cho WebEngineProfileManager.h



set(QML_FILES
    Main.qml
)

# Cờ biên dịch cho MSVC (hỗ trợ __cplusplus đúng)
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/Zc:__cplusplus>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/permissive->")

# Tạo executable
add_executable(${PROJECT_NAME} WIN32
    ${SOURCES}

    ${QML_FILES}
    ${MOC_SOURCES}
    ../../Downloads/gemini.png
    res.qrc






)
# Set the WIN32_SUBSYSTEM property to WINDOWS
set_property(TARGET ${PROJECT_NAME} PROPERTY WIN32_SUBSYSTEM WINDOWS)
# Liên kết với các thư viện Qt6 (manual)
target_link_libraries(${PROJECT_NAME}
Qt6Core.lib
    Qt6Gui.lib
    Qt6Qml.lib
    Qt6Quick.dll
     Qt6::Widgets
    Qt6::QuickControls2
    Qt6WebEngineCore.lib
    Qt6WebEngineWidgets.lib
    Qt6WebEngineQuick.lib




)

# Đặt thư mục đầu ra
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
