/*
   This file is part of the KDE project

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef KRFB_EVENTS_FAKEINPUT_FAKEINPUTEVENTSPLUGIN_H
#define KRFB_EVENTS_FAKEINPUT_FAKEINPUTEVENTSPLUGIN_H

#include "eventsplugin.h"

class EventHandler;

class FakeInputEventsPlugin : public EventsPlugin
{
    Q_OBJECT
public:
    FakeInputEventsPlugin(QObject *parent, const QVariantList &args);

    EventHandler *eventHandler() override;

private:
    Q_DISABLE_COPY(FakeInputEventsPlugin)
};

#endif  // Header guard
