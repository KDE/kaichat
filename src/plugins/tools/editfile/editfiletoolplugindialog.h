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
class EditFileToolPluginWidget;
class EditFileToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EditFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~EditFileToolPluginDialog() override;

private:
    EditFileToolPluginWidget *const mEditFileToolPluginWidget;
};
