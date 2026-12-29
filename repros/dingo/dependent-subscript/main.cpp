struct Table {
    static constexpr int values[] = {7, 11};
};

// Substituting Table should give a reference to an array of 11 ints. FTLC
// tried to index a long placeholder before T was known.
template <class T>
auto select() -> int (&)[T::values[1]];

template <class T>
using Selection = decltype(select<T>());

using Selected = Selection<Table>;
static_assert(sizeof(Selected) == 11 * sizeof(int));

int main() {}
