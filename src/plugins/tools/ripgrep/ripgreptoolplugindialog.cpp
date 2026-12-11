/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "ripgreptoolplugindialog.h"
#include "ripgreptoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
RipgrepToolPluginDialog::RipgrepToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mRipgrepToolPluginWidget(new RipgrepToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Search Text Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mRipgrepToolPluginWidget->setObjectName(u"mRipgrepToolPluginWidget"_s);
    mainLayout->addWidget(mRipgrepToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mRipgrepToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &RipgrepToolPluginDialog::reject);
    mRipgrepToolPluginWidget->load();
}

RipgrepToolPluginDialog::~RipgrepToolPluginDialog() = default;

#include "moc_ripgreptoolplugindialog.cpp"
