/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QString>

namespace EditFileToolUtils
{
[[nodiscard]] QString propertyFileName();
[[nodiscard]] QString propertyOldText();
[[nodiscard]] QString propertyNewText();
[[nodiscard]] QString outputDirectory();
void setOutputDirectory(const QString &directory);
// Return the absolute path of the file to edit, or an empty string if it is outside the output directory
[[nodiscard]] QString outputFilePath(const QString &requestedFileName);
};
