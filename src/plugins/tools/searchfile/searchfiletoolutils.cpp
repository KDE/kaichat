/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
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
    const KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    return group.readEntry(myRootDirectoryKey, QDir::homePath());
}

void SearchFileToolUtils::setRootDirectory(const QString &directory)
{
    KConfigGroup group(KSharedConfig::openConfig(), myConfigGroupName);
    group.writeEntry(myRootDirectoryKey, directory);
#if KCONFIG_VERSION >= QT_VERSION_CHECK(6, 33, 0)
    group.syncNow();
#else
    group.sync();
#endif
}
