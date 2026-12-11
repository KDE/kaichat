/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "writefiletoolutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <kconfig_version.h>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "WriteFileToolPlugin"_L1;
constexpr auto myOutputDirectoryKey = "OutputDirectory"_L1;
}

QString WriteFileToolUtils::outputDirectory()
{
    const KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    return group.readEntry(myOutputDirectoryKey, QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
}

void WriteFileToolUtils::setOutputDirectory(const QString &directory)
{
    KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    group.writeEntry(myOutputDirectoryKey, directory);
#if KCONFIG_VERSION >= QT_VERSION_CHECK(6, 33, 0)
    group.syncNow();
#else
    group.sync();
#endif
}

QString WriteFileToolUtils::propertyFileName()
{
    return u"fileName"_s;
}

QString WriteFileToolUtils::propertyContent()
{
    return u"content"_s;
}

QString WriteFileToolUtils::outputFilePath(const QString &requestedFileName)
{
    if (requestedFileName.isEmpty()) {
        return {};
    }
    const QString root = QFileInfo(outputDirectory()).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    const QFileInfo info(QDir(root), requestedFileName);
    if (info.fileName().isEmpty() || info.isDir() || info.isSymLink()) {
        return {};
    }
    const QString parentDirectory = info.dir().canonicalPath();
    if (parentDirectory.isEmpty()) {
        return {};
    }
    const QString rootPrefix = root.endsWith(u'/') ? root : root + u'/';
    if (parentDirectory != root && !parentDirectory.startsWith(rootPrefix)) {
        return {};
    }
    return QDir(parentDirectory).filePath(info.fileName());
}
