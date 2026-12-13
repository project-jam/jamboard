#include "import_ffmpeg.h"
#include "platform.h"
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>

// FFmpeg is invoked as a CLI tool (like yt-dlp) instead of linking the
// FFmpeg libraries directly. This keeps the binary free of any FFmpeg
// shared-library version dependency, so it runs on the minimum supported
// distro (Ubuntu 20.04 / Debian 10) as well as newer releases.
static bool run_ffmpeg(const std::vector<std::string>& extra) {
    std::vector<std::string> args;
    args.push_back("ffmpeg");
    args.push_back("-hide_banner");
    args.push_back("-loglevel");
    args.push_back("error");
    for (const auto& e : extra)
        args.push_back(e);
    return run_process_args(args) == 0;
}

bool ffmpeg_convert_audio(const std::string& src, const std::string& dst) {
    // Decode any input audio/video to 44.1 kHz stereo S16 WAV, matching
    // what miniaudio expects for playback and visualization.
    return run_ffmpeg({"-i", src, "-c:a", "pcm_s16le",
                       "-ar", "44100", "-ac", "2", "-y", dst});
}

bool ffmpeg_extract_thumbnail(const std::string& src, const std::string& dst) {
    // Extract the first video frame as a PPM image. Inputs without a
    // video stream (pure audio) simply fail and return false, in which
    // case the sound has no thumbnail — handled gracefully by the UI.
    return run_ffmpeg({"-i", src, "-vframes", "1", "-y", dst});
}
