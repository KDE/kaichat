/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include <Purpose/PluginBase>

class Q_DECL_EXPORT KAIChatPurposePlugin : public Purpose::PluginBase
{
    Q_OBJECT
public:
    KAIChatPurposePlugin(QObject *p, const QVariantList &);

    [[nodiscard]] Purpose::Job *createJob() const override;
};
