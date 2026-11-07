/*
   This file is part of the KDE project

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "fakeinputeventsplugin.h"

#include "fakeinputevents.h"

#include <KPluginFactory>

#include <QGuiApplication>

K_PLUGIN_CLASS(FakeInputEventsPlugin)

FakeInputEventsPlugin::FakeInputEventsPlugin(QObject *parent, const QVariantList &args)
    : EventsPlugin(parent, args)
{
}

EventHandler *FakeInputEventsPlugin::eventHandler()
{
    // works only under Wayland, and only if the compositor grants org_kde_kwin_fake_input
    if (QGuiApplication::platformName() != QLatin1String("wayland")) {
        return nullptr;
    }

    // returns nullptr if unavailable, EventsManager then tries the next plugin (xdp)
    return FakeInputEventHandler::create();
}

#include "fakeinputeventsplugin.moc"
