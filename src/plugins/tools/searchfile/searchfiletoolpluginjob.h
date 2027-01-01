/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <TextAutoGenerateText/TextAutoGenerateTextToolPluginJob>
class SearchFileToolPluginJob : public TextAutoGenerateText::TextAutoGenerateTextToolPluginJob
{
    Q_OBJECT
public:
    explicit SearchFileToolPluginJob(QObject *parent = nullptr);
    ~SearchFileToolPluginJob() override;

    void start() override;
};
