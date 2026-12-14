/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "editfiletoolplugindialog.h"
#include "editfiletoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
EditFileToolPluginDialog::EditFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mEditFileToolPluginWidget(new EditFileToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Edit File Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mEditFileToolPluginWidget->setObjectName(u"mEditFileToolPluginWidget"_s);
    mainLayout->addWidget(mEditFileToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mEditFileToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &EditFileToolPluginDialog::reject);
    mEditFileToolPluginWidget->load();
}

EditFileToolPluginDialog::~EditFileToolPluginDialog() = default;

#include "moc_editfiletoolplugindialog.cpp"
