#ifndef NSBSW_TESTS_CHECK_H
#define NSBSW_TESTS_CHECK_H

#include <stdexcept>

// assert() vanishes in Release builds, this doesn't
#define CHECK(cond)                                                            \
  if (!(cond)) {                                                               \
    throw std::runtime_error("CHECK failed: " #cond);                          \
  }

#endif
