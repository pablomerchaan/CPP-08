#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>

template <typename T>
static void test(T &container, int value, const std::string &name)
{
	std::cout << name << ": searching " << value << " -> ";
	try
	{
		typename T::iterator it = easyfind(container, value);
		std::cout << "found " << *it << " at position "
				  << std::distance(container.begin(), it) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
}

int main()
{
	std::vector<int> v;
	std::list<int> l;
	std::deque<int> d;

	for (int i = 0; i < 10; ++i)
	{
		v.push_back(i * 2);
		l.push_back(i * 3);
		d.push_front(i);
	}
	v.push_back(4); // duplicate: first occurrence must be returned

	std::cout << "--- vector ---" << std::endl;
	test(v, 4, "vector");
	test(v, 18, "vector");
	test(v, 5, "vector");

	std::cout << "--- list ---" << std::endl;
	test(l, 0, "list");
	test(l, 27, "list");
	test(l, 28, "list");

	std::cout << "--- deque ---" << std::endl;
	test(d, 9, "deque");
	test(d, 0, "deque");
	test(d, -1, "deque");

	std::cout << "--- empty vector ---" << std::endl;
	std::vector<int> empty;
	test(empty, 42, "empty");

	std::cout << "--- const vector ---" << std::endl;
	const std::vector<int> cv(v);
	try
	{
		std::vector<int>::const_iterator it = easyfind(cv, 6);
		std::cout << "const: found " << *it << std::endl;
		easyfind(cv, 7);
	}
	catch (const std::exception &e)
	{
		std::cout << "const: " << e.what() << std::endl;
	}

	std::cout << "--- modify through returned iterator ---" << std::endl;
	*easyfind(v, 18) = 100;
	test(v, 100, "vector");
	return 0;
}
