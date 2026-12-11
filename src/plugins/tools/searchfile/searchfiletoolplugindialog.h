/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QDialog>
namespace TextAutoGenerateText
{
class TextAutoGenerateTextToolPlugin;
}
class SearchFileToolPluginWidget;
class SearchFileToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SearchFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~SearchFileToolPluginDialog() override;

private:
    SearchFileToolPluginWidget *const mSearchFileToolPluginWidget;
};
