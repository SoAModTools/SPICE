spice_add_library(Bin
    BinCorpus.cpp
    BinParser.cpp
    SpiceBin.cpp
)
target_link_libraries(SpiceBin
    PUBLIC SPICE::Root
    PRIVATE SPICE::Compression
)

if(SPICE_BUILD_SCANNERS)
    add_executable(SpiceBinCorpusScan
        BinCorpusScanMain.cpp
    )
    spice_configure_target(SpiceBinCorpusScan)
    target_link_libraries(SpiceBinCorpusScan
        PRIVATE SPICE::Bin
    )
endif()
