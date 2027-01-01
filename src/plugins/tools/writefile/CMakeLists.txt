# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_writefileplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_writefileplugin HEADER kaichat_writefileplugin_debug.h IDENTIFIER KAICHAT_WRITEFILE_LOG
    CATEGORY_NAME org.kde.kaichat_writefileplugin DESCRIPTION "kaichat (writefileplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_writefileplugin
    PRIVATE
        writefiletoolplugin.h
        writefiletoolplugin.cpp
        writefiletoolpluginwidget.h
        writefiletoolpluginwidget.cpp
        writefiletoolpluginjob.h
        writefiletoolpluginjob.cpp
        writefiletoolutils.h
        writefiletoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_writefileplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_writefileplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
