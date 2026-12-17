spice_add_library(Mlk
    MlkBlenderIrExport.cpp
    MlkCorpus.cpp
    MlkParser.cpp
    MlkScanner.cpp
)
target_link_libraries(SpiceMlk
    PUBLIC SPICE::Root
    PRIVATE SPICE::Compression SPICE::MLD
)
