/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>
#include <QFileInfo>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "RipgrepToolPlugin"_L1;
constexpr auto myRootDirectoryKey = "RootDirectory"_L1;
}

QString RipgrepToolUtils::rootDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myRootDirectoryKey, QDir::homePath());
}

void RipgrepToolUtils::setRootDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myRootDirectoryKey, directory);
}

QString RipgrepToolUtils::propertyCaseSensitive()
{
    return u"caseSensitive"_s;
}

QString RipgrepToolUtils::propertyPattern()
{
    return u"pattern"_s;
}

QString RipgrepToolUtils::propertyRootDirectory()
{
    return u"rootDirectory"_s;
}

QString RipgrepToolUtils::searchDirectory(const QString &requestedDirectory)
{
    const QString root = QFileInfo(rootDirectory()).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    if (requestedDirectory.isEmpty()) {
        return root;
    }
    // Resolve symlinks and ".." so the model can't escape the configured root directory
    const QFileInfo info(requestedDirectory);
    const QString directory = info.canonicalFilePath();
    if (!info.isDir() || !ToolPluginCommonUtils::isInsideDirectory(root, directory)) {
        return {};
    }
    return directory;
}
