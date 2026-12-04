/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kaichatpurposeplugin.h"
#include <KPluginFactory>

K_PLUGIN_CLASS_WITH_JSON(KAIChatPurposePlugin, "kaichatpurposeplugin.json")

KAIChatPurposePlugin::KAIChatPurposePlugin(QObject *p, const QVariantList &)
    : Purpose::PluginBase(p)
{
}

Purpose::Job *KAIChatPurposePlugin::createJob() const
{
    // TODO
    return {};
}

#include "kaichatpurposeplugin.moc"

#include "moc_kaichatpurposeplugin.cpp"
