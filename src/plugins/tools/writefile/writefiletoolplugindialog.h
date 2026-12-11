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
class WriteFileToolPluginWidget;
class WriteFileToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit WriteFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~WriteFileToolPluginDialog() override;

private:
    WriteFileToolPluginWidget *const mWriteFileToolPluginWidget;
};
