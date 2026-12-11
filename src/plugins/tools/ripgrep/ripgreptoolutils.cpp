/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QDir>
#include <QFileInfo>
#include <kconfig_version.h>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "RipgrepToolPlugin"_L1;
constexpr auto myRootDirectoryKey = "RootDirectory"_L1;
}

QString RipgrepToolUtils::rootDirectory()
{
    const KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    return group.readEntry(myRootDirectoryKey, QDir::homePath());
}

void RipgrepToolUtils::setRootDirectory(const QString &directory)
{
    KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    group.writeEntry(myRootDirectoryKey, directory);
#if KCONFIG_VERSION >= QT_VERSION_CHECK(6, 33, 0)
    group.syncNow();
#else
    group.sync();
#endif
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
    if (directory.isEmpty() || !info.isDir()) {
        return {};
    }
    const QString rootPrefix = root.endsWith(u'/') ? root : root + u'/';
    if (directory != root && !directory.startsWith(rootPrefix)) {
        return {};
    }
    return directory;
}
