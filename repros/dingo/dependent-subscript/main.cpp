struct Table {
    static constexpr int values[] = {7, 11};
};

template <class T>
auto select() -> int (&)[T::values[1]];

template <class T>
using Selection = decltype(select<T>());

using Selected = Selection<Table>;
static_assert(sizeof(Selected) == 11 * sizeof(int));

int main() {}
