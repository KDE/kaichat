# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_editfileplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_editfileplugin HEADER kaichat_editfileplugin_debug.h IDENTIFIER KAICHAT_EDITFILE_LOG
    CATEGORY_NAME org.kde.kaichat_editfileplugin DESCRIPTION "kaichat (editfileplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_editfileplugin
    PRIVATE
        editfiletoolplugin.h
        editfiletoolplugin.cpp
        editfiletoolpluginwidget.h
        editfiletoolpluginwidget.cpp
        editfiletoolpluginjob.h
        editfiletoolpluginjob.cpp
        editfiletoolutils.h
        editfiletoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_editfileplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_editfileplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
