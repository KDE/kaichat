# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_library(kaichatpurposejob OBJECT)
target_sources(
    kaichatpurposejob
    PRIVATE
        kaichatpurposejob.h
        kaichatpurposejob.cpp
)
set_target_properties(
    kaichatpurposejob
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)
target_link_libraries(
    kaichatpurposejob
    PUBLIC
        KF6::Purpose
        KF6::KIOGui
)

# One Purpose plugin per action: each one shows up as its own entry in the share menu
function(kaichat_add_purpose_plugin name prompt)
    set(PURPOSE_PLUGIN_NAME ${name})
    set(PURPOSE_PLUGIN_PROMPT "${prompt}")
    set(PURPOSE_PLUGIN_JSON ${CMAKE_CURRENT_SOURCE_DIR}/${name}.json)
    configure_file(kaichatpurposeplugin.cpp.in ${CMAKE_CURRENT_BINARY_DIR}/${name}.cpp @ONLY)
    kcoreaddons_add_plugin(${name} SOURCES ${CMAKE_CURRENT_BINARY_DIR}/${name}.cpp INSTALL_NAMESPACE "kf6/purpose")
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(${name} kaichatpurposejob)
endfunction()

kaichat_add_purpose_plugin(kaichatpurposeplugin "")
kaichat_add_purpose_plugin(kaichatpurposeplugin_summarize "summarize")
kaichat_add_purpose_plugin(kaichatpurposeplugin_translate "translate")
kaichat_add_purpose_plugin(kaichatpurposeplugin_explaincode "explain-code")
kaichat_add_purpose_plugin(kaichatpurposeplugin_fixtext "fix-text")
