/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "directorytoolpluginwidget.h"
#include <KSeparator>
#include <KUrlRequester>
#include <QFormLayout>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateToolPluginConfigureWidget>
using namespace Qt::Literals::StringLiterals;
DirectoryToolPluginWidget::DirectoryToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin,
                                                     const QString &label,
                                                     const QString &toolTip,
                                                     QWidget *parent)
    : QWidget{parent}
    , mConfigureWidget(new TextAutoGenerateText::TextAutoGenerateToolPluginConfigureWidget(plugin, this))
    , mDirectory(new KUrlRequester(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mConfigureWidget->setObjectName(u"mConfigureWidget"_s);
    mainLayout->addWidget(mConfigureWidget);

    mainLayout->addWidget(new KSeparator(this));

    auto formLayout = new QFormLayout;
    formLayout->setObjectName(u"formLayout"_s);
    mainLayout->addLayout(formLayout);

    mDirectory->setObjectName(u"mDirectory"_s);
    mDirectory->setMode(KFile::Directory | KFile::ExistingOnly | KFile::LocalOnly);
    mDirectory->setToolTip(toolTip);
    formLayout->addRow(label, mDirectory);
    mainLayout->addStretch(1);
}

DirectoryToolPluginWidget::~DirectoryToolPluginWidget() = default;

void DirectoryToolPluginWidget::setDirectory(const QString &directory)
{
    mDirectory->setUrl(QUrl::fromLocalFile(directory));
}

QString DirectoryToolPluginWidget::directory() const
{
    return mDirectory->url().toLocalFile();
}

#include "moc_directorytoolpluginwidget.cpp"
