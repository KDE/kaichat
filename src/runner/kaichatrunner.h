/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include <KRunner/AbstractRunner>
#include <QRegularExpression>

class KAIChatRunner : public KRunner::AbstractRunner
{
    Q_OBJECT
public:
    explicit KAIChatRunner(QObject *parent, const KPluginMetaData &metaData);
    ~KAIChatRunner() override;

    void match(KRunner::RunnerContext &context) override;
    void run(const KRunner::RunnerContext &context, const KRunner::QueryMatch &match) override;

private:
    const QRegularExpression mQueryRegularExpression;
};
