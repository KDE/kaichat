/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolpluginwidget.h"
#include "ripgreptoolutils.h"
#include <KLocalizedString>
RipgrepToolPluginWidget::RipgrepToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Root directory:"),
                                i18nc("@info:tooltip", "The model can only search in this directory and its subdirectories"),
                                parent)
{
}

RipgrepToolPluginWidget::~RipgrepToolPluginWidget() = default;

void RipgrepToolPluginWidget::load()
{
    setDirectory(RipgrepToolUtils::rootDirectory());
}

void RipgrepToolPluginWidget::save()
{
    RipgrepToolUtils::setRootDirectory(directory());
}

#include "moc_ripgreptoolpluginwidget.cpp"
