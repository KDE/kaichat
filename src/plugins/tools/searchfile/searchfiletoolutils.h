/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QString>

namespace SearchFileToolUtils
{
[[nodiscard]] QString propertyPattern();
[[nodiscard]] QString propertyRootDirectory();
[[nodiscard]] QString rootDirectory();
void setRootDirectory(const QString &directory);
// Return the canonical path of requestedDirectory, or an empty string if it is outside the root directory
[[nodiscard]] QString directoryPath(const QString &requestedDirectory);
};
