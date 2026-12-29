#include "trait.h"

namespace project {
namespace issue {

template <class... T>
class target {};

}

// The partial specialization is visible in this file. During its link-time
// reparse, FTLC carried it into the next file after dropping issue::target.
template <class... T>
struct trait<issue::target<T...>> {
    static constexpr bool value = true;
};

bool uses_partial_specialization() {
    return trait<issue::target<int>>::value;
}

}
