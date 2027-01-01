# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

ecm_add_test(kaichatrunnertest.cpp
    TEST_NAME kaichatrunnertest
    NAME_PREFIX "kaichat-runner-"
    LINK_LIBRARIES Qt::Test KF6::Runner KF6::I18n
)
krunner_configure_test(kaichatrunnertest krunner_kaichat)
