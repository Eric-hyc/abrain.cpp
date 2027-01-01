#include <print>

#include "sensory/input_interfaces.hpp"

using namespace abrain::sensory;

int main() {
    ScriptedVideoSource video({{8, 8, std::vector<double>(64, 0.5), 0},
                              {8, 8, std::vector<double>(64, 0.6), 1}});
    VideoFrame frame;
    if (!video.next(frame) || frame.width != 8 || frame.pixels.size() != 64) {
        std::println(stderr, "FAIL: first video frame"); return 1;
    }
    if (!video.next(frame) || frame.tick != 1) {
        std::println(stderr, "FAIL: second video frame"); return 1;
    }
    if (video.next(frame)) { std::println(stderr, "FAIL: video must exhaust"); return 1; }
    ScriptedAudioSource audio({{std::vector<double>(8, 0.1), std::vector<double>(8, 0.2), 0}});
    AudioFrame aframe;
    if (!audio.next(aframe) || aframe.left.size() != 8 || aframe.right.size() != 8) {
        std::println(stderr, "FAIL: audio frame"); return 1;
    }
    if (audio.next(aframe)) { std::println(stderr, "FAIL: audio must exhaust"); return 1; }
    std::println("test_input_interfaces OK");
    return 0;
}
