/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include <Purpose/Job>

class KAIChatPurposeJob : public Purpose::Job
{
    Q_OBJECT
public:
    // prompt is a predefined prompt name understood by "kaichat --prompt" (empty for none)
    explicit KAIChatPurposeJob(const QString &prompt, QObject *parent = nullptr);
    ~KAIChatPurposeJob() override;

    void start() override;

private:
    const QString mPrompt;
};
