# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

ecm_add_test(readfiletoolutilstest.cpp readfiletoolutilstest.h ../readfiletoolutils.cpp
    TEST_NAME readfiletoolutilstest
    NAME_PREFIX "toolplugins-"
    LINK_LIBRARIES Qt::Test kaichattoolplugincommon
)
