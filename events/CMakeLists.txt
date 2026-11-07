add_subdirectory(x11)

# Makes sense to use only when PW framebuffer is used
if (TARGET K::KPipeWire)
    add_subdirectory(xdp)
endif()

# Direct input through org_kde_kwin_fake_input, preferred over xdp when the compositor offers it
if (TARGET K::KPipeWire AND TARGET Plasma::KWaylandClient)
    add_subdirectory(fakeinput)
endif()
