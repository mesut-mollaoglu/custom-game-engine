#ifndef LINALG_CONFIG_HPP_
#define LINALG_CONFIG_HPP_

#include <cstdint>

#ifdef USE_SIZE_T
using len_t = size_t;
#else
using len_t = int32_t;
#endif

#endif /*LINALG_CONFIG_HPP_*/