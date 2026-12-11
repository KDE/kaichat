/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "toolplugincommonutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <kconfig_version.h>

QString ToolPluginCommonUtils::readDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &defaultDirectory)
{
    const KConfigGroup group(KSharedConfig::openConfig(), groupName);
    return group.readEntry(key, defaultDirectory);
}

void ToolPluginCommonUtils::writeDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &directory)
{
    KConfigGroup group(KSharedConfig::openConfig(), groupName);
    group.writeEntry(key, directory);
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
