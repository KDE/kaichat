/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "listdirtoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "ListDirToolPlugin"_L1;
constexpr auto myRootDirectoryKey = "RootDirectory"_L1;
}

QString ListDirToolUtils::rootDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myRootDirectoryKey, QDir::homePath());
}

void ListDirToolUtils::setRootDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myRootDirectoryKey, directory);
}

QString ListDirToolUtils::propertyDirectory()
{
    return u"directory"_s;
}

QString ListDirToolUtils::directoryPath(const QString &requestedDirectory)
{
    return ToolPluginCommonUtils::directoryPath(rootDirectory(), requestedDirectory);
}
