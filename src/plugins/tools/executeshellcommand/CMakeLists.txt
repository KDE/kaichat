# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(textautogeneratetext_executeshellcommandplugin INSTALL_NAMESPACE autogeneratetext/toolplugins)

ecm_qt_declare_logging_category(textautogeneratetext_executeshellcommandplugin HEADER kaichat_executeshellcommandplugin_debug.h IDENTIFIER KAICHAT_EXECUTESHELLCOMMAND_LOG
    CATEGORY_NAME org.kde.kaichat_executeshellcommandplugin DESCRIPTION "kaichat (executeshellcommandplugin)" EXPORT KAICHAT
)

target_sources(
    textautogeneratetext_executeshellcommandplugin
    PRIVATE
        executeshellcommandtoolplugin.h
        executeshellcommandtoolplugin.cpp
        executeshellcommandtoolpluginwidget.h
        executeshellcommandtoolpluginwidget.cpp
        executeshellcommandtoolpluginjob.h
        executeshellcommandtoolpluginjob.cpp
        executeshellcommandtoolutils.h
        executeshellcommandtoolutils.cpp
)
target_link_libraries(
    textautogeneratetext_executeshellcommandplugin
    KF6::TextAutoGenerateText
    kaichattoolplugincommon
)

if(ENABLE_PCH)
    target_precompile_headers(
        textautogeneratetext_executeshellcommandplugin
        PRIVATE
            <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
    )
endif()
