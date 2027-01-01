/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QLatin1StringView>
#include <QString>

namespace ToolPluginCommonUtils
{
[[nodiscard]] QString readDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &defaultDirectory);
// An empty directory resets the entry to its default
void writeDirectory(QLatin1StringView groupName, QLatin1StringView key, const QString &directory);
[[nodiscard]] bool isInsideDirectory(const QString &canonicalRoot, const QString &canonicalPath);
// Return the canonical path of requestedDirectory (relative to rootDirectory, empty means rootDirectory itself),
// or an empty string if it is not an existing directory inside rootDirectory
[[nodiscard]] QString directoryPath(const QString &rootDirectory, const QString &requestedDirectory);
// Return the canonical path of requestedFileName (relative to rootDirectory),
// or an empty string if it is not an existing file inside rootDirectory
[[nodiscard]] QString existingFilePath(const QString &rootDirectory, const QString &requestedFileName);
[[nodiscard]] QString outputFilePath(const QString &requestedFileName, const QString &outputDirectory);
};
