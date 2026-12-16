# SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_subdirectory(core)
add_subdirectory(widgets)
add_subdirectory(apps)
add_subdirectory(plugins)
add_subdirectory(kcm)
if(KAICHAT_KRUNNER_RUNNER AND KF6Runner_FOUND)
    add_subdirectory(runner)
endif()
if(TARGET KF6::Purpose)
    add_subdirectory(purposeplugin)
endif()

if(APPLE)
    set_target_properties(
        kaichat
        PROPERTIES
            MACOSX_BUNDLE_DISPLAY_NAME
                "KAIChat"
            MACOSX_BUNDLE_BUNDLE_NAME
                "KAIChat"
            MACOSX_BUNDLE_LONG_VERSION_STRING
                "KAIChat ${KAICHAT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING
                "${KAICHAT_VERSION}"
            MACOSX_BUNDLE_BUNDLE_VERSION
                "${KAICHAT_VERSION}"
            MACOSX_BUNDLE_GUI_IDENTIFIER
                "org.kde.kaichat"
            MACOSX_BUNDLE_COPYRIGHT
                "2025-2026 The KAIChat Developers"
    )
endif()

install(PROGRAMS data/org.kde.kaichat.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES data/org.kde.kaichat.metainfo.xml DESTINATION ${KDE_INSTALL_METAINFODIR})
install(FILES data/kaichat.notifyrc DESTINATION ${KDE_INSTALL_KNOTIFYRCDIR})
install(
    PROGRAMS
        data/servicemenus/kaichat-ask.desktop
        data/servicemenus/kaichat-summarize.desktop
        data/servicemenus/kaichat-explaincode.desktop
    DESTINATION ${KDE_INSTALL_DATADIR}/kio/servicemenus
)
install(FILES data/application-vnd-kde-kaichat.xml DESTINATION ${KDE_INSTALL_MIMEDIR})
update_xdg_mimetypes(${KDE_INSTALL_MIMEDIR})
