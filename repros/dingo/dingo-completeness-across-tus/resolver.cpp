#include "completeness.h"

namespace project {

static_assert(!trait<service>::value);

bool resolves_incomplete_service() {
    return !trait<service>::value;
}

}
