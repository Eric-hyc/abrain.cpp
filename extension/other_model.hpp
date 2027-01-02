#pragma once
// Lightweight other-model (M7.2 / E1). C++23, stdlib only.
// Observes another agent's actions and predicts its next one from
// frequency history. Attribution stays separate from the self-model.
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace abrain {

class OtherModel {
   public:
    explicit OtherModel(std::string other_id) : id_(std::move(other_id)) {}
    void observe(const std::string& action) {
        history_.push_back(action);
        ++counts_[action];
    }
    [[nodiscard]] std::optional<std::string> predict_next() const {
        const std::string* best = nullptr;
        std::size_t best_count = 0;
        for (const auto& [action, count] : counts_) {
            if (count > best_count) { best_count = count; best = &action; }
        }
        return best ? std::optional<std::string>(*best) : std::nullopt;
    }
    [[nodiscard]] const std::string& other_id() const { return id_; }
    [[nodiscard]] std::size_t observations() const { return history_.size(); }
   private:
    std::string id_;
    std::vector<std::string> history_;
    std::map<std::string, std::size_t> counts_;
};

}  // namespace abrain
