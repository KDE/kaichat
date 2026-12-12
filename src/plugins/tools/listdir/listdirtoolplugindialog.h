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
class ListDirToolPluginWidget;
class ListDirToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ListDirToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~ListDirToolPluginDialog() override;

private:
    ListDirToolPluginWidget *const mListDirToolPluginWidget;
};
