# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

ecm_add_test(toolplugincommonutilstest.cpp toolplugincommonutilstest.h
    TEST_NAME toolplugincommonutilstest
    NAME_PREFIX "toolplugins-"
    LINK_LIBRARIES Qt::Test kaichattoolplugincommon KF6::ConfigCore
)
