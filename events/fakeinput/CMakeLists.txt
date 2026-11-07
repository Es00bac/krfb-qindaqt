include_directories (${CMAKE_CURRENT_SOURCE_DIR}
                     ${CMAKE_CURRENT_BINARY_DIR}
)

set (krfb_events_fakeinput_SRCS
     fakeinputevents.cpp
     fakeinputeventsplugin.cpp
)

add_library (krfb_events_fakeinput MODULE ${krfb_events_fakeinput_SRCS})

if (Qt6_VERSION VERSION_LESS "6.7.1")
    ecm_add_qtwayland_client_protocol(krfb_events_fakeinput
        PROTOCOL ${PLASMA_WAYLAND_PROTOCOLS_DIR}/fake-input.xml
        BASENAME fake-input
    )
else()
    if (Qt6_VERSION VERSION_GREATER_EQUAL "6.8.0")
        set(private_code_option "PRIVATE_CODE")
    endif()
    qt6_generate_wayland_protocol_client_sources(krfb_events_fakeinput
        ${private_code_option}
        FILES ${PLASMA_WAYLAND_PROTOCOLS_DIR}/fake-input.xml
    )
endif()

target_link_libraries (krfb_events_fakeinput
                       KF6::CoreAddons
                       Qt::Gui
                       Plasma::KWaylandClient
                       Wayland::Client
                       krfbprivate
)
set_target_properties(krfb_events_fakeinput PROPERTIES OUTPUT_NAME fakeinput)

install (TARGETS krfb_events_fakeinput
         DESTINATION ${KDE_INSTALL_PLUGINDIR}/krfb/events
)
