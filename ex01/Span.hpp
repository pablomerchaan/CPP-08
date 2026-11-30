#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <stdexcept>

class Span
{
private:
	unsigned int		_maxSize;
	std::vector<int>	_numbers;

	Span();

public:
	Span(unsigned int n);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void			addNumber(int number);
	unsigned int	shortestSpan() const;
	unsigned int	longestSpan() const;

	unsigned int	size() const;
	unsigned int	capacity() const;

	// Adds every element in [first, last) in one call.
	template <typename InputIt>
	void addNumbers(InputIt first, InputIt last);
};

#include "Span.tpp"

#endif
