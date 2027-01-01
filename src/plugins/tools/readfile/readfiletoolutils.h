/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QByteArrayView>
#include <QString>

namespace ReadFileToolUtils
{
struct LineRange {
    QString text;
    // 1-based, both 0 when no line was selected
    int firstLine = 0;
    int lastLine = 0;
    int totalLines = 0;
};

inline constexpr int defaultLimit = 1000;
inline constexpr qint64 maximumFileSize = 10 * 1024 * 1024;
inline constexpr qsizetype maximumOutputSize = 100 * 1024;

[[nodiscard]] QString propertyFileName();
[[nodiscard]] QString propertyOffset();
[[nodiscard]] QString propertyLimit();
[[nodiscard]] QString rootDirectory();
void setRootDirectory(const QString &directory);
// Return the canonical path of requestedFileName, or an empty string if it is not an existing file inside the root directory
[[nodiscard]] QString filePath(const QString &requestedFileName);
[[nodiscard]] bool isBinary(QByteArrayView data);
// Select at most limit lines from offset (1-based), stopping before the text exceeds maximumOutputSize.
// An offset below 1 means 1, a limit below 1 means defaultLimit.
[[nodiscard]] LineRange extractLines(const QString &content, int offset, int limit);
};
