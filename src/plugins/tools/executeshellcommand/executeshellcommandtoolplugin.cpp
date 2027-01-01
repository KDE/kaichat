/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "executeshellcommandtoolplugin.h"
#include "directorytoolplugindialog.h"
#include "executeshellcommandtoolpluginjob.h"
#include "executeshellcommandtoolpluginwidget.h"
#include "executeshellcommandtoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(ExecuteShellCommandToolPlugin, "textautogeneratetext_executeshellcommandplugin.json")

using namespace Qt::Literals::StringLiterals;
ExecuteShellCommandToolPlugin::ExecuteShellCommandToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "execute_shell_command_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The shell command to execute, run in the configured working directory"));
        prop.setName(ExecuteShellCommandToolUtils::propertyCommand());
        mProperties.append(std::move(prop));
    }

    mRequired = {ExecuteShellCommandToolUtils::propertyCommand()};
}

ExecuteShellCommandToolPlugin::~ExecuteShellCommandToolPlugin() = default;

QString ExecuteShellCommandToolPlugin::displayName() const
{
    return i18n("Execute Shell Command");
}

QString ExecuteShellCommandToolPlugin::description() const
{
    return i18n("Use this tool to execute a shell command and get its output");
}

void ExecuteShellCommandToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new ExecuteShellCommandToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *ExecuteShellCommandToolPlugin::callTool()
{
    return new ExecuteShellCommandToolPluginJob(this);
}

QString ExecuteShellCommandToolPlugin::iconName() const
{
    return u"utilities-terminal"_s;
}

int ExecuteShellCommandToolPlugin::order() const
{
    return 40;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk ExecuteShellCommandToolPlugin::risk() const
{
    return TextToolRisk::Execute;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory ExecuteShellCommandToolPlugin::toolCategory() const
{
    return TextToolCategory::System;
}
#endif

#include "executeshellcommandtoolplugin.moc"
#include "moc_executeshellcommandtoolplugin.cpp"
