/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "executeshellcommandtoolpluginwidget.h"
#include "executeshellcommandtoolutils.h"
#include <KLocalizedString>
ExecuteShellCommandToolPluginWidget::ExecuteShellCommandToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Working directory:"),
                                i18nc("@info:tooltip", "The shell commands are executed in this directory"),
                                parent)
{
}

ExecuteShellCommandToolPluginWidget::~ExecuteShellCommandToolPluginWidget() = default;

void ExecuteShellCommandToolPluginWidget::load()
{
    setDirectory(ExecuteShellCommandToolUtils::workingDirectory());
}

void ExecuteShellCommandToolPluginWidget::save()
{
    if (const QString dir = directory(); !dir.isEmpty()) {
        ExecuteShellCommandToolUtils::setWorkingDirectory(dir);
    }
}

#include "moc_executeshellcommandtoolpluginwidget.cpp"
