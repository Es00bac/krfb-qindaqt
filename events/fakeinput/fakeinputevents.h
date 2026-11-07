/*
   This file is part of the KDE project

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef EVENTS_FAKEINPUTEVENTS_H
#define EVENTS_FAKEINPUTEVENTS_H

#include "../../krfb/events.h"

#include <QPoint>
#include <QRect>
#include <memory>

namespace KWayland
{
namespace Client
{
class ConnectionThread;
}
}

class FakeInputProtocol;

/**
 * Injects input through the privileged org_kde_kwin_fake_input global. Needs a framebuffer
 * that captures a single output directly and reports its logical geometry through the
 * "output_geometry" custom property.
 */
class FakeInputEventHandler : public EventHandler
{
    Q_OBJECT
public:
    ~FakeInputEventHandler() override;

    /** @returns nullptr if the global is not available */
    static FakeInputEventHandler *create();

    bool isUsable() override;
    void handleKeyboard(bool down, rfbKeySym key) override;
    void handlePointer(int buttonMask, int x, int y) override;

private:
    FakeInputEventHandler();

    std::unique_ptr<FakeInputProtocol> m_protocol;
    KWayland::Client::ConnectionThread *m_connection = nullptr;
    QRect m_outputGeometry;
    int m_buttonMask = 0;
    QPoint m_lastPos = QPoint(-1, -1);
};

#endif
