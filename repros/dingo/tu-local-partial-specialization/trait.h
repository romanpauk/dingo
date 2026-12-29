#pragma once

namespace project {

template <class T>
struct trait {
    static constexpr bool value = false;
};

bool uses_partial_specialization();

}
