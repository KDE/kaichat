# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_searchfileplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_searchfileplugin HEADER kaichat_searchfileplugin_debug.h IDENTIFIER KAICHAT_SEARCHFILE_LOG
    CATEGORY_NAME org.kde.kaichat_searchfileplugin DESCRIPTION "kaichat (searchfileplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_searchfileplugin
    PRIVATE
        searchfiletoolplugin.h
        searchfiletoolplugin.cpp
        searchfiletoolpluginwidget.h
        searchfiletoolpluginwidget.cpp
        searchfiletoolpluginjob.h
        searchfiletoolpluginjob.cpp
        searchfiletoolutils.h
        searchfiletoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_searchfileplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_searchfileplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
