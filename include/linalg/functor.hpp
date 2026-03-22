#ifndef LINALG_FUNCTOR_HPP_
#define LINALG_FUNCTOR_HPP_

#include <stdint.h>

namespace linalg
{

template <typename T>
struct oper
{
    uint8_t placeholder;
};

template <typename T>
struct functor
{
    T operator()(const T&) const;
};

}; /*namespace linalg*/

#include "functor.inl"

#endif /*LINALG_FUNCTOR_HPP_*/