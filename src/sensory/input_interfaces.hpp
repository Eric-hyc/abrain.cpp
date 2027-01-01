#pragma once
// Reserved audio/video input interfaces (M2). C++23, standard library only.
// Raw frames/samples must NOT go straight to a model or tokeniser:
// sources only feed the retina/cochlea, which emit sparse events.
#include <cstdint>
#include <vector>

namespace abrain::sensory {

struct VideoFrame {
    int width = 0;
    int height = 0;
    std::vector<double> pixels;  // size == width * height
    std::int64_t tick = 0;
};

struct AudioFrame {
    std::vector<double> left;
    std::vector<double> right;
    std::int64_t tick = 0;
};

class VideoSource {
   public:
    virtual ~VideoSource() = default;
    [[nodiscard]] virtual bool next(VideoFrame& out) = 0;
};

class AudioSource {
   public:
    virtual ~AudioSource() = default;
    [[nodiscard]] virtual bool next(AudioFrame& out) = 0;
};

class ScriptedVideoSource final : public VideoSource {
   public:
    explicit ScriptedVideoSource(std::vector<VideoFrame> frames) : frames_(std::move(frames)) {}
    [[nodiscard]] bool next(VideoFrame& out) override {
        if (pos_ >= frames_.size()) return false;
        out = frames_[pos_++];
        return true;
    }
   private:
    std::vector<VideoFrame> frames_;
    std::size_t pos_ = 0;
};

class ScriptedAudioSource final : public AudioSource {
   public:
    explicit ScriptedAudioSource(std::vector<AudioFrame> frames) : frames_(std::move(frames)) {}
    [[nodiscard]] bool next(AudioFrame& out) override {
        if (pos_ >= frames_.size()) return false;
        out = frames_[pos_++];
        return true;
    }
   private:
    std::vector<AudioFrame> frames_;
    std::size_t pos_ = 0;
};

}  // namespace abrain::sensory
