# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_listdirplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_listdirplugin HEADER kaichat_listdirplugin_debug.h IDENTIFIER KAICHAT_LISTDIR_LOG
    CATEGORY_NAME org.kde.kaichat_listdirplugin DESCRIPTION "kaichat (listdirplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_listdirplugin
    PRIVATE
        listdirtoolplugin.h
        listdirtoolplugin.cpp
        listdirtoolpluginwidget.h
        listdirtoolpluginwidget.cpp
        listdirtoolpluginjob.h
        listdirtoolpluginjob.cpp
        listdirtoolutils.h
        listdirtoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_listdirplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_listdirplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
