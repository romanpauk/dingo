#include "completeness.h"

namespace project {

struct service {
    int value;
};

#ifdef DIRECT_REGISTRATION_CHECK
// Registration should check the complete definition visible in this file.
static_assert(sizeof(service) > 0);
#else
// Instantiating this trait as true here and as false in the resolver violates
// the one-definition rule. FTLC reuses the first result during link and fails
// this assertion.
static_assert(trait<service>::value);
#endif

}

int main() {
    return project::resolves_incomplete_service() ? 0 : 1;
}
