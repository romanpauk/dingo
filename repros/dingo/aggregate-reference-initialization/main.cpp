#include <type_traits>

struct Value {};
Value selected, fallback;

struct Argument {
    template <class T>
    operator T&() const {
        if constexpr (std::is_volatile_v<T>)
            return fallback;
        else
            return selected;
    }
};

struct Aggregate {
    Value& member;
};

int main() {
    // The member's declared type is Value&, so T should be Value and the
    // reference should bind to selected. FTLC used a const volatile reference
    // as the conversion target, which made it bind to fallback.
    Aggregate result{Argument{}};
    return &result.member != &selected;
}
