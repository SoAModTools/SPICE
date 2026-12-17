spice_add_library(Ect
    EctFileWriter.cpp
    EctParser.cpp
    SpiceEct.cpp
)
target_link_libraries(SpiceEct
    PRIVATE SPICE::Compression SPICE::Root
)
