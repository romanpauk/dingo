#pragma once

namespace project {

struct service;

struct yes {
    static constexpr bool value = true;
};

struct no {
    static constexpr bool value = false;
};

template <class T, decltype(sizeof(0)) = sizeof(T)>
yes complete(int);

template <class T>
no complete(...);

template <class T>
struct trait : decltype(complete<T>(0)) {};

bool resolves_incomplete_service();

}
