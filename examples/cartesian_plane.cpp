// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <beman/bounds_test/config.hpp>
#include <beman/bounds_test/bounds_test.hpp>

#if BEMAN_BOUNDS_TEST_USE_MODULES()
import std;
#else
    #include <iostream>
    #include <optional>
    #include <type_traits>
#endif

namespace bt = beman::bounds_test;

template <typename T>
concept SignedNumber = std::is_arithmetic_v<T> && std::is_signed_v<T>;

template <SignedNumber T>
struct Point {
    T x;
    T y;
};

template <SignedNumber T>
constexpr auto try_reflect_x_axis(Point<T>& p) noexcept {
    return bt::can_negate(p.y) ? std::optional<Point<T>>{std::in_place, p.x, static_cast<T>(-p.y)} : std::nullopt;
}

template <SignedNumber T>
constexpr auto try_reflect_y_axis(Point<T>& p) noexcept {
    return bt::can_negate(p.x) ? std::optional<Point<T>>{std::in_place, static_cast<T>(-p.x), p.y} : std::nullopt;
}

int main() {
    auto test_reflect = [&](auto& pt) {
        std::cout << "Original: (" << pt.x << ", " << pt.y << ")\n";
        if (auto r = try_reflect_x_axis(pt))
            std::cout << "\tRefleted across X: (" << r->x << ", " << r->y << ")\n";
        else
            std::cout << "\tRefelction across X would cause overflow\n";

        if (auto r = try_reflect_y_axis(pt))
            std::cout << "\tRefleted across Y: (" << r->x << ", " << r->y << ")\n";
        else
            std::cout << "\tRefelction across Y would cause overflow\n";
    };

    Point<int> p{7, 15};
    test_reflect(p);
    Point<int> q{12, std::numeric_limits<int>::min()};
    test_reflect(q);
}
