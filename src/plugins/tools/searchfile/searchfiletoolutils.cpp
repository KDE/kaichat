/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolutils.h"

using namespace Qt::Literals::StringLiterals;

QString SearchFileToolUtils::propertyPattern()
{
    return u"pattern"_s;
}

QString SearchFileToolUtils::propertyRootDirectory()
{
    return u"rootDirectory"_s;
}
