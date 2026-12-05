#pragma once
#include <coroutine>
#include <exception>
#include <utility>

template <typename T>
class generator {
public:
    struct promise_type;
    using handle_type = std::coroutine_handle<promise_type>;

    struct promise_type {
        T current_value;

        generator get_return_object() {
            return generator{ handle_type::from_promise(*this) };
        }

        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        std::suspend_always yield_value(T value) noexcept {
            current_value = std::move(value);
            return {};
        }

        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };

    explicit generator(handle_type h) : coro(h) {}
    ~generator() {
        if (coro) {
            coro.destroy();
        }
    }

    generator(const generator&) = delete;
    generator& operator=(const generator&) = delete;

    generator(generator&& other) noexcept : coro(other.coro) {
        other.coro = {};
    }

    generator& operator=(generator&& other) noexcept {
        if (this != &other) {
            if (coro) {
                coro.destroy();
            }
            coro = other.coro;
            other.coro = {};
        }
        return *this;
    }

    struct iterator {
        handle_type coro;
        bool done;

        void operator++() {
            coro.resume();
            done = coro.done();
        }

        const T& operator*() const {
            return coro.promise().current_value;
        }

        bool operator==(std::default_sentinel_t) const {
            return done;
        }
    };

    iterator begin() {
        if (coro) {
            coro.resume();
            return { coro, coro.done() };
        }
        return { {}, true };
    }

    std::default_sentinel_t end() {
        return {};
    }

private:
    handle_type coro;
};