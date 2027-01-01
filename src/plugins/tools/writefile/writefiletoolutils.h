/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QString>

namespace WriteFileToolUtils
{
[[nodiscard]] QString propertyFileName();
[[nodiscard]] QString propertyContent();
[[nodiscard]] QString outputDirectory();
void setOutputDirectory(const QString &directory);
};
