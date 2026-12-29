#include "trait.h"

int main() {
    // The other file selects its partial specialization. trait<int> here
    // selects the primary template. Both object-file orders should link.
    return project::uses_partial_specialization() && !project::trait<int>::value
        ? 0 : 1;
}
