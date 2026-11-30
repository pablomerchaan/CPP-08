#include "Span.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <cstdlib>
#include <ctime>
#include <climits>

static void subjectTest()
{
	std::cout << "--- subject test ---" << std::endl;
	Span sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);

	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
}

static void exceptionTests()
{
	std::cout << "--- exceptions ---" << std::endl;
	Span sp(2);

	try { sp.shortestSpan(); }
	catch (const std::exception &e) { std::cout << "empty: " << e.what() << std::endl; }

	sp.addNumber(1);
	try { sp.longestSpan(); }
	catch (const std::exception &e) { std::cout << "one number: " << e.what() << std::endl; }

	sp.addNumber(2);
	try { sp.addNumber(3); }
	catch (const std::exception &e) { std::cout << "full: " << e.what() << std::endl; }

	Span zero(0);
	try { zero.addNumber(42); }
	catch (const std::exception &e) { std::cout << "N = 0: " << e.what() << std::endl; }

	std::vector<int> big(10, 7);
	Span small(5);
	try { small.addNumbers(big.begin(), big.end()); }
	catch (const std::exception &e) { std::cout << "range too big: " << e.what() << std::endl; }
	std::cout << "size after failed range insert: " << small.size() << std::endl;
}

static void edgeValuesTest()
{
	std::cout << "--- edge values ---" << std::endl;
	Span sp(3);
	sp.addNumber(INT_MIN);
	sp.addNumber(INT_MAX);
	sp.addNumber(0);
	std::cout << "shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "longest:  " << sp.longestSpan() << std::endl;

	Span dup(3);
	dup.addNumber(5);
	dup.addNumber(-5);
	dup.addNumber(5);
	std::cout << "duplicates -> shortest: " << dup.shortestSpan() << std::endl;
}

static void copyTest()
{
	std::cout << "--- copy ---" << std::endl;
	Span a(3);
	a.addNumber(1);
	a.addNumber(10);

	Span b(a);
	Span c(1);
	c = a;
	a.addNumber(100);

	std::cout << "a longest: " << a.longestSpan()
			  << ", b longest: " << b.longestSpan()
			  << ", c longest: " << c.longestSpan() << std::endl;
}

static void rangeTest()
{
	std::cout << "--- range insert (list) ---" << std::endl;
	std::list<int> lst;
	lst.push_back(-20);
	lst.push_back(4);
	lst.push_back(30);
	lst.push_back(7);

	Span sp(10);
	sp.addNumbers(lst.begin(), lst.end());
	sp.addNumber(100);
	std::cout << "size: " << sp.size() << "/" << sp.capacity() << std::endl;
	std::cout << "shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "longest:  " << sp.longestSpan() << std::endl;
}

static void bigTest(unsigned int n)
{
	std::cout << "--- " << n << " random numbers ---" << std::endl;
	std::vector<int> values;
	values.reserve(n);
	for (unsigned int i = 0; i < n; ++i)
		values.push_back(std::rand());

	Span sp(n);
	sp.addNumbers(values.begin(), values.end());
	std::cout << "size: " << sp.size() << std::endl;
	std::cout << "shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "longest:  " << sp.longestSpan() << std::endl;

	// Known answer check: 0..n-1 stored in reverse order
	std::vector<int> seq;
	for (int i = n - 1; i >= 0; --i)
		seq.push_back(i);
	Span known(n);
	known.addNumbers(seq.begin(), seq.end());
	std::cout << "0.." << n - 1 << " -> shortest: " << known.shortestSpan()
			  << ", longest: " << known.longestSpan() << std::endl;
}

int main()
{
	std::srand(std::time(NULL));
	subjectTest();
	exceptionTests();
	edgeValuesTest();
	copyTest();
	rangeTest();
	bigTest(10000);
	bigTest(1000000);
	return 0;
}
