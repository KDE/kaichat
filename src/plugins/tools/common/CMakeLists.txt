# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_library(kaichattoolplugincommon STATIC)
set_target_properties(
    kaichattoolplugincommon
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)
target_sources(
    kaichattoolplugincommon
    PRIVATE
        directorytoolplugindialog.h
        directorytoolplugindialog.cpp
        directorytoolpluginwidget.h
        directorytoolpluginwidget.cpp
        toolplugincommonutils.h
        toolplugincommonutils.cpp
)
target_include_directories(kaichattoolplugincommon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(
    kaichattoolplugincommon
    PUBLIC
        KF6::TextAutoGenerateText
    PRIVATE
        KF6::KIOWidgets
        KF6::ConfigCore
)

if(ENABLE_PCH)
    target_precompile_headers(
        kaichattoolplugincommon
        PRIVATE
            <QWidget>
            <QDir>
            <QVBoxLayout>
    )
endif()

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
