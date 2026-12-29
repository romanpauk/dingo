#include <type_traits>

struct Value {};

struct Tag {
    friend auto selected(Tag);
};

template <class T>
struct ExceptionSpec {
    // The friend exposes which conversion's exception specification was instantiated.
    friend auto selected(Tag) { return std::is_lvalue_reference<T>{}; }
    static constexpr bool no_throw = std::is_lvalue_reference_v<T>;
};

struct Argument {
    template <class T>
    operator T&() const noexcept(ExceptionSpec<T&>::no_throw);

    template <class T>
    operator T() noexcept(ExceptionSpec<T>::no_throw);
};

void accept(Value&) noexcept;
// Overload resolution selects operator Value&(), so its noexcept is needed.
// FTLC evaluated the unselected value conversion's noexcept too early and
// recorded the wrong answer in selected(Tag{}).
using AcceptResult = decltype(accept(Argument{}));
static_assert(decltype(selected(Tag{}))::value,
              "only the selected lvalue conversion needs its exception specification");
static_assert(noexcept(accept(Argument{})));

int main() {}
