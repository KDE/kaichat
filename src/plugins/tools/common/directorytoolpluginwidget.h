/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QWidget>
namespace TextAutoGenerateText
{
class TextAutoGenerateToolPluginConfigureWidget;
class TextAutoGenerateTextToolPlugin;
}
class KUrlRequester;
class DirectoryToolPluginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DirectoryToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin,
                                       const QString &label,
                                       const QString &toolTip,
                                       QWidget *parent = nullptr);
    ~DirectoryToolPluginWidget() override;

    void setDirectory(const QString &directory);
    [[nodiscard]] QString directory() const;

    virtual void load() = 0;
    virtual void save() = 0;

private:
    TextAutoGenerateText::TextAutoGenerateToolPluginConfigureWidget *const mConfigureWidget;
    KUrlRequester *const mDirectory;
};
