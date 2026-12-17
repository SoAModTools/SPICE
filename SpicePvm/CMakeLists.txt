spice_add_library(Pvm
    Decoding/PvrDecoder.cpp
    Encoding/PvmEncoder.cpp
    Encoding/PvrEncoder.cpp
    Model/PvmTextureModel.cpp
    Parsing/PvmParser.cpp
)
target_link_libraries(SpicePvm
    PRIVATE SPICE::Root
)
