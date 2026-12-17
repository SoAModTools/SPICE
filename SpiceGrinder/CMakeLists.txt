add_executable(SpiceGrinder
    Cli/CliParser.cpp
    main.cpp
)
spice_configure_target(SpiceGrinder)
target_link_libraries(SpiceGrinder
    PRIVATE SPICE::Mix
)
target_compile_definitions(SpiceGrinder PRIVATE _CRT_SECURE_NO_WARNINGS)
