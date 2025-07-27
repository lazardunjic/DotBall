cmake_minimum_required(VERSION 3.16)

project(DotBall VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network Multimedia)

include_directories("${CMAKE_CURRENT_SOURCE_DIR}/src")

set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        src/mainwindow.ui
        src/gameSettings.ui
        src/lobbywindow.cpp
        src/lobbywindow.h
        src/player.h src/player.cpp
        src/ball.h src/ball.cpp
        src/team.h src/team.cpp
        src/gameSettings.h src/gameSettings.cpp
        src/mode.h src/mode.cpp
        src/gameSettings.ui

        images/dot.png
        images/DtBall.gif
        images/image1.jpeg
        images/background.jpeg
        images/image3.jpeg
        images/button.png
        images/settings.png
        images/lobby1.png
        images/lobby2.png
        images/help.png
        images/pitch.png

        sounds/AylexEnergizer.mp3
        sounds/ballKick.wav

        src/bestPlayers.h
        src/bestPlayers.cpp
        src/bestPlayers.ui


        src/help.h
        src/help.cpp
        src/help.ui



        src/game.h src/game.cpp
        src/host.h src/host.cpp
        src/newGameSettings.h src/newGameSettings.cpp
        src/timer.h src/timer.cpp
        src/goalLimit.h src/goalLimit.cpp
        src/field.h src/field.cpp
        src/playernode.h src/playernode.cpp
        src/ballnode.h src/ballnode.cpp
        src/server.h src/server.cpp
        src/client.h src/client.cpp
        src/lobbywindow.cpp

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(DotBall
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        resources.qrc
        src/movingcontrol.h src/movingcontrol.cpp

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET DotBall APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(DotBall SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(DotBall
            ${PROJECT_SOURCES}
            resources.qrc
        )
    endif()
endif()


target_link_libraries(DotBall
    PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
    PRIVATE Qt${QT_VERSION_MAJOR}::Network
    PRIVATE Qt${QT_VERSION_MAJOR}::Multimedia
)
# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.DotBall)
endif()
set_target_properties(DotBall PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS DotBall
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(DotBall)
endif()
