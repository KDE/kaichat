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
class ExecuteShellCommandToolPluginWidget;
class ExecuteShellCommandToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ExecuteShellCommandToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~ExecuteShellCommandToolPluginDialog() override;

private:
    ExecuteShellCommandToolPluginWidget *const mExecuteShellCommandToolPluginWidget;
};
