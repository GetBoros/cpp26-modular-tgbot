#-------------------------------------------------------------------------------------------------------------
cmake_minimum_required(VERSION 4.3.0)
#-------------------------------------------------------------------------------------------------------------
project(ALib_CBWatcher VERSION 0.1)  # Project name for IDE`s
#-------------------------------------------------------------------------------------------------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat    # Containers, demuxing/muxing, I/O protocols
    libavcodec     # Decoders and encoders (video, audio, images)
    libavutil      # Core utilities, AVFrame, pixel descriptors, imgutils
    libswscale     # Image scaling and pixel format conversion (YUV <-> RGB/RGBA)
    libswresample  # Audio resampling and sample format conversion
    libavfilter    # Filter graphs (crop, scale, overlay, etc.)
    libavdevice    # Device capture (camera, screen, audio input)
)
#-------------------------------------------------------------------------------------------------------------
add_library(ALib_CBWatcher STATIC)  # Create a static library
target_sources(ALib_CBWatcher
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/FFmpeg_Probe.cppm
        src/Lib_CBWatcher.cppm

    PRIVATE
        src/FFmpeg_Probe.cpp
        src/Lib_CBWatcher.cpp
)
#-------------------------------------------------------------------------------------------------------------
set_target_properties(ALib_CBWatcher PROPERTIES
    CXX_STANDARD 26
    CXX_STANDARD_REQUIRED ON
    CXX_SCAN_FOR_MODULES ON
    CXX_MODULE_STD ON
)
#-------------------------------------------------------------------------------------------------------------
# target_compile_options(ALib_CBWatcher PRIVATE -freflection)  # #include <meta>
#-------------------------------------------------------------------------------------------------------------
target_link_libraries(ALib_CBWatcher PRIVATE
    PkgConfig::FFMPEG
    pthread  # <-- threads Linux
) # Link the library to the executable
#-------------------------------------------------------------------------------------------------------------
target_include_directories(ALib_CBWatcher PUBLIC
    /usr/local/include  # simdjson or ixwebsocket includes here
)
#-------------------------------------------------------------------------------------------------------------
