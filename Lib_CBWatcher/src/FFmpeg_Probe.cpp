//------------------------------------------------------------------------------------------------------------
module;
#include "FFmpeg_Headers.h"
module AFFmpeg_Probe;
//------------------------------------------------------------------------------------------------------------
import std;
//------------------------------------------------------------------------------------------------------------




// AFFmpeg_Probe
void AFFmpeg_Probe::Show_Image_Info(std::string_view image_path) const
{
    int result = 0;
    int stream_index = -1;
    int64_t file_size = 0;
    std::string path_str {};
    char error_buf[AV_ERROR_MAX_STRING_SIZE] {};
    AVFormatContext *raw_context = nullptr;
    AVFormatContext *format_context = nullptr;
    AVStream *video_stream = nullptr;
    AVCodecParameters *codec_params = nullptr;
    const AVPixFmtDescriptor *pix_desc = nullptr;
    const AVDictionaryEntry *tag = nullptr;
    const char *container_name = nullptr;
    const char *codec_name = nullptr;
    const char *pix_fmt_name = nullptr;
    const char *color_range_name = nullptr;
    const char *color_space_name = nullptr;
    std::unique_ptr<AVFormatContext, void (*)(AVFormatContext *)> context_guard { nullptr, [](AVFormatContext *ctx) { avformat_close_input(&ctx); } };  // RAII guard to auto-close AVFormatContext on exit

    if (image_path.empty() == true)
    {
        std::println(stderr, "[FFmpeg_Probe] Image path is empty.");

        return;
    }

    path_str = std::string(image_path);  // Guarantees null-terminated C-string for FFmpeg API

    result = avformat_open_input(&raw_context, path_str.c_str(), nullptr, nullptr);  // Allocates raw_context and opens file/container header
    if (result < 0)
    {
        av_strerror(result, error_buf, sizeof(error_buf) );  // Converts negative FFmpeg error code into readable text
        std::println(stderr, "[FFmpeg_Probe] Failed to open '{}': {}", path_str, error_buf);

        return;
    }

    context_guard.reset(raw_context);  // Transfers raw_context ownership to RAII guard for automatic avformat_close_input
    format_context = context_guard.get();

    result = avformat_find_stream_info(format_context, nullptr);  // Probes stream packets/headers to populate width, pix_fmt, codecpar
    if (result < 0)
    {
        av_strerror(result, error_buf, sizeof(error_buf) );
        std::println(stderr, "[FFmpeg_Probe] Failed to read stream info: {}", error_buf);

        return;
    }

    stream_index = av_find_best_stream(format_context, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);  // Finds primary image/video stream index
    if (stream_index < 0)
    {
        std::println(stderr, "[FFmpeg_Probe] No image/video stream found in '{}'.", path_str);

        return;
    }

    video_stream = format_context->streams[stream_index];  // Grabs target image/video stream pointer by its index
    codec_params = video_stream->codecpar;  // Extracts stream codec properties (dimensions, pixel format, codec ID)
    file_size = (format_context->pb != nullptr) ? avio_size(format_context->pb) : -1;  // Queries byte size via FFmpeg I/O context (pb)

    if ( (format_context->iformat != nullptr) && (format_context->iformat->name != nullptr) )
        container_name = format_context->iformat->name;
    else
        container_name = "unknown";

    codec_name = avcodec_get_name(codec_params->codec_id);  // Converts AVCodecID enum to string (e.g. "mjpeg", "png")
    pix_fmt_name = av_get_pix_fmt_name(static_cast<AVPixelFormat>(codec_params->format) );  // Converts AVPixelFormat enum to string (e.g. "yuvj420p", "rgba")
    color_range_name = av_color_range_name(codec_params->color_range);
    color_space_name = av_color_space_name(codec_params->color_space);
    pix_desc = av_pix_fmt_desc_get(static_cast<AVPixelFormat>(codec_params->format) );  // Gets pixel layout descriptor (channels, bit depth, alpha flag)

    std::println("=== Image Info ===");
    std::println("Path:        {}", path_str);
    if (file_size >= 0)
        std::println("File size:   {} bytes ({:.2f} MB)", file_size, static_cast<double>(file_size) / (1024.0 * 1024.0) );
    std::println("Container:   {}", container_name);
    std::println("Codec:       {}", (codec_name != nullptr) ? codec_name : "unknown");
    std::println("Resolution:  {}x{}", codec_params->width, codec_params->height);
    std::println("Pixel fmt:   {}", (pix_fmt_name != nullptr) ? pix_fmt_name : "unknown");
    std::println("Color range: {}", (color_range_name != nullptr) ? color_range_name : "unknown");
    std::println("Color space: {}", (color_space_name != nullptr) ? color_space_name : "unknown");

    if (pix_desc != nullptr)
        std::println("Components:  {} ({} bpp, alpha: {})", pix_desc->nb_components, av_get_bits_per_pixel(pix_desc), ( (pix_desc->flags & AV_PIX_FMT_FLAG_ALPHA) != 0) ? "yes" : "no");

    for (tag = av_dict_iterate(format_context->metadata, nullptr); tag != nullptr; tag = av_dict_iterate(format_context->metadata, tag) )  // Container-level metadata (e.g. EXIF)
        std::println("Meta [fmt]:  {} = {}", tag->key, tag->value);

    for (tag = av_dict_iterate(video_stream->metadata, nullptr); tag != nullptr; tag = av_dict_iterate(video_stream->metadata, tag) )  // Stream-level metadata tags
        std::println("Meta [strm]: {} = {}", tag->key, tag->value);

    std::println("==================");
}
//------------------------------------------------------------------------------------------------------------