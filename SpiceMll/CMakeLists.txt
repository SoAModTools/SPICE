spice_add_library(Mll
    MllArchiveIr.cpp
    MllBinaryExporter.cpp
    MllCorpus.cpp
    MllParser.cpp
    SpiceMll.cpp
    StandaloneMldTextureScan.cpp
)
target_link_libraries(SpiceMll
    PUBLIC SPICE::Root SPICE::Bin
    PRIVATE SPICE::Compression SPICE::Gvm
)

if(SPICE_BUILD_SCANNERS)
    add_executable(SpiceMllCorpusScan
        MllCorpusScanMain.cpp
    )
    spice_configure_target(SpiceMllCorpusScan)
    target_link_libraries(SpiceMllCorpusScan
        PRIVATE SPICE::Mll SPICE::Gvm
    )
endif()
