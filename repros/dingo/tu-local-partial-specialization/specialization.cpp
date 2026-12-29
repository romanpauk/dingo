#include "trait.h"

namespace project {
namespace issue {

template <class... T>
class target {};

}

template <class... T>
struct trait<issue::target<T...>> {
    static constexpr bool value = true;
};

bool uses_partial_specialization() {
    return trait<issue::target<int>>::value;
}

}
