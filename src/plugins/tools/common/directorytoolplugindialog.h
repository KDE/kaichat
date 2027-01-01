/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QDialog>
namespace TextAutoGenerateText
{
class TextAutoGenerateTextToolPlugin;
}
class DirectoryToolPluginWidget;
class DirectoryToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    // Takes ownership of widget; loads its settings now and saves them when the dialog is accepted.
    explicit DirectoryToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin,
                                       DirectoryToolPluginWidget *widget,
                                       QWidget *parent = nullptr);
    ~DirectoryToolPluginDialog() override;

private:
    DirectoryToolPluginWidget *const mDirectoryToolPluginWidget;
};
