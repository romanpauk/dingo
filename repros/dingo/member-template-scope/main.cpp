#include <type_traits>

template <class T>
struct Container {
    static constexpr bool enabled = true;

    template <class U, std::enable_if_t<enabled, int> = 0>
    explicit Container(U* input) : value(*input) {}

    int value;
};

int main() {
    int input = 7;
    Container<int> container(&input);
    return container.value != 7;
}
