/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include <Purpose/Job>

class KAIChatPurposeJob : public Purpose::Job
{
    Q_OBJECT
public:
    explicit KAIChatPurposeJob(QObject *parent = nullptr);
    ~KAIChatPurposeJob() override;

    void start() override;
};
