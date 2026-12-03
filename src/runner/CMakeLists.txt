# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(krunner_kaichat INSTALL_NAMESPACE "kf6/krunner")

ecm_qt_declare_logging_category(krunner_kaichat HEADER kaichat_runner_debug.h
    IDENTIFIER KAICHAT_KRUNNER_LOG
    CATEGORY_NAME org.kde.kaichat_krunner_plugin
    DESCRIPTION "kaichat plugin krunner"
    EXPORT KAICHAT
)
target_sources(
    krunner_kaichat
    PRIVATE
        kaichatrunner.h
        kaichatrunner.cpp
)

target_link_libraries(
    krunner_kaichat
    Qt::Gui
    KF6::Runner
    KF6::I18n
    KF6::KIOGui
    KF6::JobWidgets
)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
