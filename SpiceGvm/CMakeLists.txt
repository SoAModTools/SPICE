spice_add_library(Gvm
    Decoding/GvrDecoder.cpp
    Encoding/GvrEncoder.cpp
    Image/PngCodec.cpp
    Ir/GvrImageIr.cpp
    Model/GvmTextureModel.cpp
    Parsing/GvmParser.cpp
    ../third-party/lodepng/lodepng.cpp
)
target_link_libraries(SpiceGvm
    PRIVATE SPICE::Compression SPICE::Root
)
