/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "searchfiletoolplugindialog.h"
#include "searchfiletoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
SearchFileToolPluginDialog::SearchFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mSearchFileToolPluginWidget(new SearchFileToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Search File Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mSearchFileToolPluginWidget->setObjectName(u"mSearchFileToolPluginWidget"_s);
    mainLayout->addWidget(mSearchFileToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mSearchFileToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &SearchFileToolPluginDialog::reject);
    mSearchFileToolPluginWidget->load();
}

SearchFileToolPluginDialog::~SearchFileToolPluginDialog() = default;

#include "moc_searchfiletoolplugindialog.cpp"
