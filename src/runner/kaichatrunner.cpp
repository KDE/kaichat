/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kaichatrunner.h"

KAIChatRunner::KAIChatRunner(QObject *parent, const KPluginMetaData &metaData)
    : AbstractRunner(parent, metaData)
{
}

KAIChatRunner::~KAIChatRunner() = default;

void KAIChatRunner::match(KRunner::RunnerContext &context)
{
    Q_UNUSED(context)
    // TODO
}

void KAIChatRunner::run(const KRunner::RunnerContext &context, const KRunner::QueryMatch &match)
{
    Q_UNUSED(context)
    Q_UNUSED(match)
    // TODO
}

#include "moc_kaichatrunner.cpp"
