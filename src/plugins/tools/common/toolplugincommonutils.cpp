/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "toolplugincommonutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QDir>
#include <QFileInfo>
#include <kconfig_version.h>

using namespace Qt::Literals::StringLiterals;

QString ToolPluginCommonUtils::readDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &defaultDirectory)
{
    const KConfigGroup group(KSharedConfig::openConfig(), groupName);
    return group.readEntry(key, defaultDirectory);
}

void ToolPluginCommonUtils::writeDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &directory)
{
    KConfigGroup group(KSharedConfig::openConfig(), groupName);
    if (directory.isEmpty()) {
        group.revertToDefault(key);
    } else {
        group.writeEntry(key, directory);
    }
#if KCONFIG_VERSION >= QT_VERSION_CHECK(6, 33, 0)
    group.syncNow();
#else
    group.sync();
#endif
}

bool ToolPluginCommonUtils::isInsideDirectory(const QString &canonicalRoot, const QString &canonicalPath)
{
    if (canonicalRoot.isEmpty() || canonicalPath.isEmpty()) {
        return false;
    }
    if (canonicalPath == canonicalRoot) {
        return true;
    }
    const QString rootPrefix = canonicalRoot.endsWith(u'/') ? canonicalRoot : canonicalRoot + u'/';
    return canonicalPath.startsWith(rootPrefix);
}

QString ToolPluginCommonUtils::directoryPath(const QString &rootDirectory, const QString &requestedDirectory)
{
    const QString root = QFileInfo(rootDirectory).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    // An empty directory means the root directory itself
    const QFileInfo info(QDir(root), requestedDirectory.isEmpty() ? u"."_s : requestedDirectory);
    if (!info.isDir()) {
        return {};
    }
    // Resolve symlinks and ".." so the model can't escape the root directory
    const QString path = info.canonicalFilePath();
    if (!isInsideDirectory(root, path)) {
        return {};
    }
    return path;
}

QString ToolPluginCommonUtils::existingFilePath(const QString &rootDirectory, const QString &requestedFileName)
{
    if (requestedFileName.isEmpty()) {
        return {};
    }
    const QString root = QFileInfo(rootDirectory).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    const QFileInfo info(QDir(root), requestedFileName);
    if (!info.isFile()) {
        return {};
    }
    // Resolve symlinks and ".." so the model can't escape the root directory
    const QString path = info.canonicalFilePath();
    if (!isInsideDirectory(root, path)) {
        return {};
    }
    return path;
}

QString ToolPluginCommonUtils::outputFilePath(const QString &requestedFileName, const QString &outputDirectory)
{
    if (requestedFileName.isEmpty()) {
        return {};
    }
    const QString root = QFileInfo(outputDirectory).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    const QFileInfo info(QDir(root), requestedFileName);
    if (info.fileName().isEmpty() || info.isDir() || info.isSymLink()) {
        return {};
    }
    const QString parentDirectory = info.dir().canonicalPath();
    if (!ToolPluginCommonUtils::isInsideDirectory(root, parentDirectory)) {
        return {};
    }
    return QDir(parentDirectory).filePath(info.fileName());
}
