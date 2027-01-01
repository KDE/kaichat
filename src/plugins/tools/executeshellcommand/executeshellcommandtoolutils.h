/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QString>

namespace ExecuteShellCommandToolUtils
{
[[nodiscard]] QString propertyCommand();
[[nodiscard]] QString workingDirectory();
void setWorkingDirectory(const QString &directory);
};
