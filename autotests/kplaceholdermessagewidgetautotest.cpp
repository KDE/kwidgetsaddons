/*
    SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include <KPlaceholderMessageWidget>

#include <QAction>
#include <QCoreApplication>
#include <QIcon>
#include <QLabel>
#include <QListWidget>
#include <QPixmap>
#include <QTest>
#include <QToolButton>

#include "windowscheck.h"

class KPlaceholderMessageWidgetTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testDefaults()
    {
        KPlaceholderMessageWidget w;
        QVERIFY(w.title().isEmpty());
        QVERIFY(w.text().isEmpty());
        QCOMPARE(w.textFormat(), Qt::PlainText);
    }

    void testActionLifecycle()
    {
        KPlaceholderMessageWidget w;

        auto *action = new QAction(QIcon::fromTheme(QStringLiteral("list-add")), QStringLiteral("Add"), &w);
        w.addAction(action);

        const auto buttons = w.findChildren<QToolButton *>();
        QCOMPARE(buttons.size(), 1);
        QToolButton *button = buttons.first();
        QCOMPARE(button->defaultAction(), action);
        QVERIFY(!button->isHidden());

        w.removeAction(action);
        QVERIFY(button->isHidden());

        // Re-adding should show the button again.
        w.addAction(action);
        QCOMPARE(button->defaultAction(), action);
        QVERIFY(!button->isHidden());

        // Deleting the action should also hide the button.
        delete action;
        QVERIFY(button->isHidden());
    }

    void testCentersOverItemView()
    {
        if (isWindowsCI()) {
            QSKIP("GUI Tests on Windows CI are not supported");
        }

        QListWidget view;
        view.resize(400, 300);

        auto *placeholder = new KPlaceholderMessageWidget(&view);
        placeholder->setTitle(QStringLiteral("Empty"));
        placeholder->show();

        view.show();
        QVERIFY(QTest::qWaitForWindowExposed(&view));

        QVERIFY(placeholder->width() > 0);
        QVERIFY(placeholder->height() > 0);
        QCOMPARE(placeholder->x(), (view.width() - placeholder->width()) / 2);
        QCOMPARE(placeholder->y(), (view.height() - placeholder->height()) / 2);

        // Trigger repositioning explicitly via resize.
        view.resize(600, 400);

        QVERIFY(placeholder->width() > 0);
        QVERIFY(placeholder->height() > 0);
        QCOMPARE(placeholder->x(), (view.width() - placeholder->width()) / 2);
        QCOMPARE(placeholder->y(), (view.height() - placeholder->height()) / 2);
    }
};

QTEST_MAIN(KPlaceholderMessageWidgetTest)

#include "kplaceholdermessagewidgetautotest.moc"
