#include "completeness.h"

namespace project {

// Only the forward declaration is visible here, so the trait evaluates false.
static_assert(!trait<service>::value);

bool resolves_incomplete_service() {
    return !trait<service>::value;
}

}
