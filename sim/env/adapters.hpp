#pragma once
// Environment adapters (M7.3). C++23, stdlib only.
// One core, many rooms: studio / virtual room / virtual desktop.
// Adapters only translate names and sizes; the self-model travels
// unchanged between environments (identity continuity).
#include <string>

namespace abrain::sim {

struct EnvironmentInfo {
    std::string name;
    int canvas_width = 8;
    int canvas_height = 8;
    bool supports_drawing = false;
    bool supports_speech = false;
};

class EnvironmentAdapter {
   public:
    virtual ~EnvironmentAdapter() = default;
    [[nodiscard]] virtual EnvironmentInfo info() const = 0;
    [[nodiscard]] virtual std::string describe_self(const std::string& self_state) const = 0;
};

class StudioAdapter final : public EnvironmentAdapter {
   public:
    [[nodiscard]] EnvironmentInfo info() const override { return {"studio", 8, 8, true, true}; }
    [[nodiscard]] std::string describe_self(const std::string& self_state) const override {
        return "studio:" + self_state;
    }
};

class RoomAdapter final : public EnvironmentAdapter {
   public:
    [[nodiscard]] EnvironmentInfo info() const override { return {"room", 8, 8, false, true}; }
    [[nodiscard]] std::string describe_self(const std::string& self_state) const override {
        return "room:" + self_state;
    }
};

class DesktopAdapter final : public EnvironmentAdapter {
   public:
    [[nodiscard]] EnvironmentInfo info() const override { return {"desktop", 16, 16, true, false}; }
    [[nodiscard]] std::string describe_self(const std::string& self_state) const override {
        return "desktop:" + self_state;
    }
};

}  // namespace abrain::sim
