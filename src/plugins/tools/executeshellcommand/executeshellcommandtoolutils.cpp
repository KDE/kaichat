/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "executeshellcommandtoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "ExecuteShellCommandToolPlugin"_L1;
constexpr auto myWorkingDirectoryKey = "WorkingDirectory"_L1;
}

QString ExecuteShellCommandToolUtils::workingDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myWorkingDirectoryKey, QDir::homePath());
}

void ExecuteShellCommandToolUtils::setWorkingDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myWorkingDirectoryKey, directory);
}

QString ExecuteShellCommandToolUtils::propertyCommand()
{
    return u"command"_s;
}
