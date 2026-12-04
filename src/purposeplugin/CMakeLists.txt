# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(kaichatpurposeplugin SOURCES kaichatpurposeplugin.cpp kaichatpurposeplugin.h INSTALL_NAMESPACE "kf6/purpose")

target_sources(
    kaichatpurposeplugin
    PRIVATE
        kaichatpurposejob.h
        kaichatpurposejob.cpp
)
target_link_libraries(
    kaichatpurposeplugin
    Qt::DBus
    KF6::Purpose
    KF6::KIOGui
)
