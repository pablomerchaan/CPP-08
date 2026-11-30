#ifndef SPAN_TPP
#define SPAN_TPP

#include <iterator>

template <typename InputIt>
void Span::addNumbers(InputIt first, InputIt last)
{
	std::vector<int> incoming(first, last);
	if (incoming.size() > _maxSize - _numbers.size())
		throw std::length_error("Span: not enough room for this range");
	_numbers.insert(_numbers.end(), incoming.begin(), incoming.end());
}

#endif
