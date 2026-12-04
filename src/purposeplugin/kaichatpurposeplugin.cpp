/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kaichatpurposeplugin.h"

KAIChatPurposePlugin::KAIChatPurposePlugin(QObject *p, const QVariantList &)
    : Purpose::PluginBase(p)
{
}

Purpose::Job *KAIChatPurposePlugin::createJob() const
{
    // TODO
    return {};
}
