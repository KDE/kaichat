# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_readfileplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_readfileplugin HEADER kaichat_readfileplugin_debug.h IDENTIFIER KAICHAT_READFILE_LOG
    CATEGORY_NAME org.kde.kaichat_readfileplugin DESCRIPTION "kaichat (readfileplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_readfileplugin
    PRIVATE
        readfiletoolplugin.h
        readfiletoolplugin.cpp
        readfiletoolpluginwidget.h
        readfiletoolpluginwidget.cpp
        readfiletoolpluginjob.h
        readfiletoolpluginjob.cpp
        readfiletoolutils.h
        readfiletoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_readfileplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_readfileplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
