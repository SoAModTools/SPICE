find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SpiceRack WIN32
    main.cpp
    MainWindow.cpp
    DocumentWorkbenches.cpp
    EctWorkbench.cpp
    MldEntryInspector.cpp
    SstSmlWorkbench.cpp
    TextureViewport.cpp
    TaskController.cpp
)
spice_configure_target(SpiceRack)
target_link_libraries(SpiceRack
    PRIVATE SPICE::Mix Qt6::Widgets
)
target_compile_definitions(SpiceRack PRIVATE QT_NO_DEPRECATED_WARNINGS)
if(WIN32)
    add_custom_command(TARGET SpiceRack POST_BUILD
        COMMAND Qt6::windeployqt "$<IF:$<CONFIG:Debug>,--debug,--release>"
                --no-translations "$<TARGET_FILE:SpiceRack>"
        VERBATIM
    )
endif()
