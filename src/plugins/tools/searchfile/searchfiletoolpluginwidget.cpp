/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolpluginwidget.h"
#include "searchfiletoolutils.h"
#include <KLocalizedString>
#include <QDir>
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
    const QString dir = directory();
    SearchFileToolUtils::setRootDirectory(dir.isEmpty() ? QDir::homePath() : dir);
}
#include "moc_searchfiletoolpluginwidget.cpp"
