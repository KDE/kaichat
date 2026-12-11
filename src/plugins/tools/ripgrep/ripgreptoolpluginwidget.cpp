/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolpluginwidget.h"
#include "ripgreptoolutils.h"
#include <KLocalizedString>
#include <KUrlRequester>
#include <QDir>
#include <QFormLayout>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateToolPluginConfigureWidget>
using namespace Qt::Literals::StringLiterals;
RipgrepToolPluginWidget::RipgrepToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QWidget{parent}
    , mConfigureWidget(new TextAutoGenerateText::TextAutoGenerateToolPluginConfigureWidget(plugin, this))
    , mRootDirectory(new KUrlRequester(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mConfigureWidget->setObjectName(u"mConfigureWidget"_s);
    mainLayout->addWidget(mConfigureWidget);

    auto formLayout = new QFormLayout;
    formLayout->setObjectName(u"formLayout"_s);
    mainLayout->addLayout(formLayout);

    mRootDirectory->setObjectName(u"mRootDirectory"_s);
    mRootDirectory->setMode(KFile::Directory | KFile::ExistingOnly | KFile::LocalOnly);
    mRootDirectory->setToolTip(i18nc("@info:tooltip", "The model can only search in this directory and its subdirectories"));
    formLayout->addRow(i18nc("@label:textbox", "Root directory:"), mRootDirectory);
    mainLayout->addStretch(1);
}

RipgrepToolPluginWidget::~RipgrepToolPluginWidget() = default;

void RipgrepToolPluginWidget::load()
{
    mRootDirectory->setUrl(QUrl::fromLocalFile(RipgrepToolUtils::rootDirectory()));
}

void RipgrepToolPluginWidget::save()
{
    const QString directory = mRootDirectory->url().toLocalFile();
    RipgrepToolUtils::setRootDirectory(directory.isEmpty() ? QDir::homePath() : directory);
}

#include "moc_ripgreptoolpluginwidget.cpp"
