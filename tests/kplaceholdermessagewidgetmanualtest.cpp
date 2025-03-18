/*
 * SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>
 *
 * SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "kplaceholdermessagewidget.h"

#include <QAction>
#include <QApplication>
#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>

using namespace Qt::StringLiterals;

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationName(u"kplaceholdermessagewidgettest"_s);

    QDialog dialog;
    dialog.resize(640, 480);

    auto *layout = new QVBoxLayout(&dialog);
    dialog.setLayout(layout);

    auto *list = new QListWidget(&dialog);
    layout->addWidget(list);

    auto *placeholder = new KPlaceholderMessageWidget(list);
    placeholder->setIcon(QIcon::fromTheme(u"edit-none"_s));
    placeholder->setTitle(u"No rooms found"_s);

    auto *exploreAction = new QAction(QIcon::fromTheme(u"compass"_s), u"Explore Rooms"_s, &app);
    QObject::connect(exploreAction, &QAction::triggered, &app, [exploreAction] {
        qCritical() << "Explore rooms clicked";
        delete exploreAction;
    });
    placeholder->addAction(exploreAction);

    dialog.show();

    return app.exec();
}
