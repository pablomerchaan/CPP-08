#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <stdexcept>

// Returns an iterator to the first occurrence of `value` in `container`.
// Throws std::runtime_error if the value is not present.
template <typename T>
typename T::iterator easyfind(T &container, int value);

template <typename T>
typename T::const_iterator easyfind(const T &container, int value);

#include "easyfind.tpp"

#endif
