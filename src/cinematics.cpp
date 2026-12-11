#include "cinematics.h"
#include "audio.h"
#include "config.h"
#include <vlc/vlc.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <mutex>
#include <vector>

struct Cinematic::Impl {
    // Same 4:3 aspect as the original 1440x1080 clip.
    static constexpr unsigned width = 640, height = 480;

    libvlc_instance_t* vlc = nullptr;
    libvlc_media_player_t* player = nullptr;
    Texture2D texture{};
    std::mutex mutex;
    std::vector<std::uint8_t> decoded;
    std::vector<Color> upload;
    bool fresh = false;
    bool hasFrame = false;

    Impl() : decoded(width * height * 4), upload(width * height) {}

    static void* lockFrame(void* opaque, void** planes) {
        auto& self = *static_cast<Impl*>(opaque);
        self.mutex.lock();
        *planes = self.decoded.data();
        return nullptr;
    }

    static void unlockFrame(void* opaque, void*, void* const*) {
        auto& self = *static_cast<Impl*>(opaque);
        self.fresh = true;
        self.mutex.unlock();
    }

    static void displayFrame(void*, void*) {}

    ~Impl() {
        if (player) {
            libvlc_media_player_stop(player);
            libvlc_media_player_release(player);
        }
        if (vlc) libvlc_release(vlc);
        if (texture.id) UnloadTexture(texture);
    }
};

Cinematic::Cinematic() : impl(std::make_unique<Impl>()) {}
Cinematic::~Cinematic() = default;

void Cinematic::start() {
    auto& v = *impl;
    const auto path = config::asset("videos", "crash.mp4");
    if (!std::filesystem::is_regular_file(path))
        throw std::runtime_error("Missing " + path.string());

    v.vlc = libvlc_new(0, nullptr);
    if (!v.vlc) throw std::runtime_error("Cannot start libVLC. Check its plugins.");

    auto* media = libvlc_media_new_path(v.vlc, path.u8string().c_str());
    if (!media) throw std::runtime_error("Cannot open crash.mp4.");

    v.player = libvlc_media_player_new_from_media(media);
    libvlc_media_release(media);
    if (!v.player) throw std::runtime_error("Cannot create the video player.");

    Image black = GenImageColor(Impl::width, Impl::height, BLACK);
    ImageFormat(&black, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    v.texture = LoadTextureFromImage(black);
    UnloadImage(black);
    if (!v.texture.id) throw std::runtime_error("Cannot create the video texture.");

    libvlc_video_set_callbacks(v.player, Impl::lockFrame, Impl::unlockFrame,
                               Impl::displayFrame, &v);
    libvlc_video_set_format(v.player, "RV32", Impl::width, Impl::height,
                            Impl::width * 4);
    if (libvlc_media_player_play(v.player) < 0)
        throw std::runtime_error("Cannot play crash.mp4.");
    libvlc_audio_set_volume(v.player, audio::cinematicVolume);
}

void Cinematic::update() {
    auto& v = *impl;
    if (libvlc_media_player_get_state(v.player) == libvlc_Error)
        throw std::runtime_error("Video playback failed. Check the VLC plugins.");

    {
        std::lock_guard<std::mutex> guard(v.mutex);
        if (!v.fresh) return;
        for (std::size_t i = 0; i < v.upload.size(); ++i) {
            const auto* p = &v.decoded[4 * i];
            v.upload[i] = {p[2], p[1], p[0], 255};
        }
        v.fresh = false;
    }
    UpdateTexture(v.texture, v.upload.data());
    v.hasFrame = true;
}

bool Cinematic::finished() const {
    return libvlc_media_player_get_state(impl->player) == libvlc_Ended;
}

float Cinematic::brightness() const {
    constexpr float fadeMs = 450.0f;
    const auto now = libvlc_media_player_get_time(impl->player);
    const auto length = libvlc_media_player_get_length(impl->player);
    float alpha = std::clamp(float(now) / fadeMs, 0.0f, 1.0f);
    if (length > 0)
        alpha = std::min(alpha, std::clamp(float(length - now) / fadeMs, 0.0f, 1.0f));
    return alpha;
}

void Cinematic::draw(Rectangle dest) const {
    if (!impl->hasFrame) return;
    auto t = impl->texture;
    DrawTexturePro(t, {0, 0, float(t.width), float(t.height)}, dest,
                   {}, 0, Fade(WHITE, brightness()));
}