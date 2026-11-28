#pragma once

#include <functional>
#include <vector>

template<typename... Args>
class Event {
public:

    void trigger(Args... args) {
        for (auto& callback : hooked) {
            callback(args...);
        }
    }

    void hook(std::function<void(Args...)> callback) {
        hooked.push_back(callback);
    }

private:
    std::vector<std::function<void(Args...)>> hooked;
};
