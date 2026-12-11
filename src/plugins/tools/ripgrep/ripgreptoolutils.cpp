/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolutils.h"
#include <QDir>
#include <QFileInfo>

using namespace Qt::Literals::StringLiterals;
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
    const QString homeDirectory = QFileInfo(QDir::homePath()).canonicalFilePath();
    if (requestedDirectory.isEmpty()) {
        return homeDirectory;
    }
    // Resolve symlinks and ".." so the model can't escape the home directory
    const QFileInfo info(requestedDirectory);
    const QString directory = info.canonicalFilePath();
    if (directory.isEmpty() || !info.isDir()) {
        return {};
    }
    if (directory != homeDirectory && !directory.startsWith(homeDirectory + u'/')) {
        return {};
    }
    return directory;
}
