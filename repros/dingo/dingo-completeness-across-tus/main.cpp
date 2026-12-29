#include "completeness.h"

namespace project {

struct service {
    int value;
};

#ifdef DIRECT_REGISTRATION_CHECK
static_assert(sizeof(service) > 0);
#else
static_assert(trait<service>::value);
#endif

}

int main() {
    return project::resolves_incomplete_service() ? 0 : 1;
}
