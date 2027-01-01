/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolpluginwidget.h"
#include "searchfiletoolutils.h"
#include <KLocalizedString>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateToolPluginConfigureWidget>
using namespace Qt::Literals::StringLiterals;
SearchFileToolPluginWidget::SearchFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Root directory:"),
                                i18nc("@info:tooltip", "The model can only search in this directory and its subdirectories"),
                                parent)
{
}

SearchFileToolPluginWidget::~SearchFileToolPluginWidget() = default;

void SearchFileToolPluginWidget::load()
{
    setDirectory(SearchFileToolUtils::rootDirectory());
}

void SearchFileToolPluginWidget::save()
{
    SearchFileToolUtils::setRootDirectory(directory());
}
#include "moc_searchfiletoolpluginwidget.cpp"
