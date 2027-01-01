# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_ripgrepplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_ripgrepplugin HEADER kaichat_ripgrepplugin_debug.h IDENTIFIER KAICHAT_RIPGREP_LOG
    CATEGORY_NAME org.kde.kaichat_ripgrepplugin DESCRIPTION "kaichat (ripgrepplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_ripgrepplugin
    PRIVATE
        ripgreptoolplugin.h
        ripgreptoolplugin.cpp
        ripgreptoolpluginwidget.h
        ripgreptoolpluginwidget.cpp
        ripgreptoolpluginjob.h
        ripgreptoolpluginjob.cpp
        ripgreptoolutils.h
        ripgreptoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_ripgrepplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_ripgrepplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
