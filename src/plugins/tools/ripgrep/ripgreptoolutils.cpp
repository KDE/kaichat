/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolutils.h"

using namespace Qt::Literals::StringLiterals;
QString RipgrepToolUtils::propertyPattern()
{
    return u"pattern"_s;
}

QString RipgrepToolUtils::rootDirectory()
{
    return u"rootDirectory"_s;
}
