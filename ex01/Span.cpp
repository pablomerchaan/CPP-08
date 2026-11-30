#include "Span.hpp"
#include <algorithm>
#include <numeric>

Span::Span() : _maxSize(0) {}

Span::Span(unsigned int n) : _maxSize(n)
{
	_numbers.reserve(n);
}

Span::Span(const Span &other) : _maxSize(other._maxSize), _numbers(other._numbers) {}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
		throw std::length_error("Span: container is full");
	_numbers.push_back(number);
}

// Spans are returned as unsigned int: the distance between two ints can be
// up to 2^32 - 1 (INT_MAX - INT_MIN), which overflows int but fits unsigned.
unsigned int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw std::logic_error("Span: need at least two numbers");

	// Work in long so differences between extreme ints cannot overflow.
	std::vector<long> sorted(_numbers.begin(), _numbers.end());
	std::sort(sorted.begin(), sorted.end());

	// After sorting, the smallest gap is always between neighbours.
	std::vector<long> diffs(sorted.size());
	std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());
	return static_cast<unsigned int>(*std::min_element(diffs.begin() + 1, diffs.end()));
}

unsigned int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw std::logic_error("Span: need at least two numbers");

	int min = *std::min_element(_numbers.begin(), _numbers.end());
	int max = *std::max_element(_numbers.begin(), _numbers.end());
	return static_cast<unsigned int>(static_cast<long>(max) - min);
}

unsigned int Span::size() const
{
	return _numbers.size();
}

unsigned int Span::capacity() const
{
	return _maxSize;
}
