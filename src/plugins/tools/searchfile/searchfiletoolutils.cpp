/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "SearchFileToolUtils"_L1;
constexpr auto myRootDirectoryKey = "RootDirectory"_L1;
}

QString SearchFileToolUtils::propertyPattern()
{
    return u"pattern"_s;
}

QString SearchFileToolUtils::propertyRootDirectory()
{
    return u"rootDirectory"_s;
}

QString SearchFileToolUtils::rootDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myRootDirectoryKey, QDir::homePath());
}

void SearchFileToolUtils::setRootDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myRootDirectoryKey, directory);
}

QString SearchFileToolUtils::directoryPath(const QString &requestedDirectory)
{
    return ToolPluginCommonUtils::directoryPath(rootDirectory(), requestedDirectory);
}
