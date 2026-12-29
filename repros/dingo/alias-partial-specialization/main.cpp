#include <type_traits>

template <class T, class = void>
struct HasMember : std::false_type {};

template <class T>
struct HasMember<T, std::void_t<typename T::member>> : std::true_type {};

struct First {
    using member = int;
};

struct Next {
    using member = char;
};

struct Missing {};

template <class>
using Answer = typename HasMember<First>::type;

static_assert(Answer<int>::value);
static_assert(HasMember<Next>::value);
static_assert(!HasMember<Missing>::value);

int main() {}
