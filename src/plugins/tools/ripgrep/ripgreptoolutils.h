/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QString>

namespace RipgrepToolUtils
{
[[nodiscard]] QString propertyPattern();
[[nodiscard]] QString propertyRootDirectory();
[[nodiscard]] QString searchDirectory(const QString &requestedDirectory);
[[nodiscard]] QString rootDirectory();
[[nodiscard]] QString propertyCaseSensitive();
void setRootDirectory(const QString &directory);
};
