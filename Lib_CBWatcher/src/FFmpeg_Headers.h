#pragma once
//------------------------------------------------------------------------------------------------------------
// Pre-include standard headers outside extern "C" so libstdc++ wrappers (<math.h>, <stdlib.h>, etc.)
// do not give C language linkage to std:: internals and conflict with `import std;`
#include <errno.h>
#include <float.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//------------------------------------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

// IWYU pragma: begin_exports
#include <libavformat/avformat.h>      // Containers, demuxing/muxing, I/O protocols
#include <libavcodec/avcodec.h>        // Video/audio/image decoders and encoders
#include <libavutil/avutil.h>          // Core types, logging, error codes
#include <libavutil/imgutils.h>        // Image buffer allocation and layout helpers
#include <libavutil/pixdesc.h>         // Pixel format descriptors (AVPixelFormat -> name)
#include <libswscale/swscale.h>        // Image scaling and pixel format conversion
#include <libswresample/swresample.h>  // Audio resampling and format conversion
#include <libavfilter/avfilter.h>      // Filter graphs (crop, scale, overlay)
#include <libavdevice/avdevice.h>      // Device capture (webcam, screen, audio)
// IWYU pragma: end_exports

#ifdef __cplusplus
}
#endif
//------------------------------------------------------------------------------------------------------------