#include "trait.h"

int main() {
    return project::uses_partial_specialization() && !project::trait<int>::value
        ? 0 : 1;
}
