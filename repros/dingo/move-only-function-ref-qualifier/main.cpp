#include <functional>
#include <type_traits>

using signature = int(int&);
using unrelated = int() &&;
// Both wrappers should have the same type and be callable as lvalues. FTLC
// carried the unrelated && qualifier into from_alias.
using from_alias = std::move_only_function<signature>;
using direct = std::move_only_function<int(int&)>;
static_assert(std::is_same_v<from_alias, direct>);

int main() {
    int value = 5;
    from_alias wrapped = [](int& arg) { return arg; };
    return wrapped(value) == 5 ? 0 : 1;
}
