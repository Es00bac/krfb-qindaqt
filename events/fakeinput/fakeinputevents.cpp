/*
   This file is part of the KDE project

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "fakeinputevents.h"

#include "qwayland-fake-input.h"

#include <KWayland/Client/connection_thread.h>
#include <KWayland/Client/registry.h>

#include <linux/input.h>

#include <QEventLoop>
#include <QTimer>
#include <QDebug>

#include <algorithm>

using namespace KWayland::Client;

// fake_input states: 1 = pressed, 0 = released; axes: 0 = vertical, 1 = horizontal
// scroll distance of one wheel notch, same as KWin uses
static const qreal AXIS_STEP = 15.0;

class FakeInputProtocol : public QtWayland::org_kde_kwin_fake_input
{
public:
    FakeInputProtocol(Registry *registry, int id, int version)
        : QtWayland::org_kde_kwin_fake_input(*registry, id, version)
    {
    }

    ~FakeInputProtocol() override
    {
        destroy();
    }
};

FakeInputEventHandler::FakeInputEventHandler() = default;

FakeInputEventHandler::~FakeInputEventHandler() = default;

FakeInputEventHandler *FakeInputEventHandler::create()
{
    auto handler = new FakeInputEventHandler;
    auto connection = ConnectionThread::fromApplication(handler);
    if (!connection) {
        delete handler;
        return nullptr;
    }

    auto registry = new Registry(handler);

    bool found = false;
    quint32 name = 0;
    quint32 version = 0;
    QEventLoop loop;
    QTimer::singleShot(2000, &loop, &QEventLoop::quit);
    const auto announceConnection = connect(registry, &Registry::interfaceAnnounced, handler, [&](const QByteArray &interface, quint32 n, quint32 v) {
        if (interface == "org_kde_kwin_fake_input") {
            found = true;
            name = n;
            version = v;
        }
    });
    connect(registry, &Registry::interfacesAnnounced, &loop, &QEventLoop::quit);
    registry->create(connection);
    registry->setup();
    loop.exec();
    disconnect(announceConnection);

    // keyboard_keysym was added in version 6
    if (!found || version < 6) {
        delete handler;
        return nullptr;
    }

    handler->m_protocol = std::make_unique<FakeInputProtocol>(registry, name, 6);
    handler->m_protocol->authenticate(QStringLiteral("krfb"), QStringLiteral("Remote desktop access"));
    handler->m_connection = connection;
    connection->flush();
    return handler;
}

bool FakeInputEventHandler::isUsable()
{
    // the framebuffer must capture an output directly, otherwise we can't map coordinates
    const auto fb = frameBuffer();
    m_outputGeometry = fb ? fb->customProperty(QStringLiteral("output_geometry")).toRect() : QRect();
    return m_outputGeometry.isValid();
}

void FakeInputEventHandler::handleKeyboard(bool down, rfbKeySym keySym)
{
    m_protocol->keyboard_keysym(keySym, down ? 1 : 0);
    m_connection->flush();
}

void FakeInputEventHandler::handlePointer(int buttonMask, int x, int y)
{
    const auto fb = frameBuffer();
    if (!fb || fb->width() <= 0 || fb->height() <= 0) {
        return;
    }

    if (QPoint(x, y) != m_lastPos) {
        m_lastPos = QPoint(x, y);
        // framebuffer pixels -> global logical coordinates
        x = std::clamp(x, 0, fb->width() - 1);
        y = std::clamp(y, 0, fb->height() - 1);
        const qreal gx = m_outputGeometry.x() + x * qreal(m_outputGeometry.width()) / fb->width();
        const qreal gy = m_outputGeometry.y() + y * qreal(m_outputGeometry.height()) / fb->height();
        m_protocol->pointer_motion_absolute(wl_fixed_from_double(gx), wl_fixed_from_double(gy));
    }

    if (buttonMask != m_buttonMask) {
        // bits 0-2 are the buttons, 3-6 the wheel (up, down, left, right)
        static const int buttons[] = { BTN_LEFT, BTN_MIDDLE, BTN_RIGHT };
        for (int i = 0; i < 7; ++i) {
            const bool was = (m_buttonMask >> i) & 0x01;
            const bool now = (buttonMask >> i) & 0x01;
            if (was == now) {
                continue;
            }
            if (i < 3) {
                m_protocol->button(buttons[i], now ? 1 : 0);
            } else if (now) {
                const uint axis = i < 5 ? 0 : 1;
                // wheel up scrolls negative, wheel left too
                const qreal step = (i == 3 || i == 5) ? -AXIS_STEP : AXIS_STEP;
                m_protocol->axis(axis, wl_fixed_from_double(step));
            }
        }
        m_buttonMask = buttonMask;
    }
    m_connection->flush();
}
