#include "MutantStack.hpp"
#include <iostream>
#include <list>
#include <vector>
#include <string>
#include <algorithm>

static void subjectTest()
{
	std::cout << "--- subject test (MutantStack) ---" << std::endl;
	MutantStack<int> mstack;

	mstack.push(5);
	mstack.push(17);

	std::cout << mstack.top() << std::endl;

	mstack.pop();

	std::cout << mstack.size() << std::endl;

	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	//[...]
	mstack.push(0);

	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
}

static void listTest()
{
	std::cout << "--- same test (std::list) ---" << std::endl;
	std::list<int> mstack;

	mstack.push_back(5);
	mstack.push_back(17);

	std::cout << mstack.back() << std::endl;

	mstack.pop_back();

	std::cout << mstack.size() << std::endl;

	mstack.push_back(3);
	mstack.push_back(5);
	mstack.push_back(737);
	//[...]
	mstack.push_back(0);

	std::list<int>::iterator it = mstack.begin();
	std::list<int>::iterator ite = mstack.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::list<int> s(mstack);
}

static void extraTests()
{
	std::cout << "--- reverse iteration ---" << std::endl;
	MutantStack<int> ms;
	for (int i = 1; i <= 5; ++i)
		ms.push(i * 10);
	for (MutantStack<int>::reverse_iterator rit = ms.rbegin(); rit != ms.rend(); ++rit)
		std::cout << *rit << " ";
	std::cout << std::endl;

	std::cout << "--- modify through iterator ---" << std::endl;
	for (MutantStack<int>::iterator it = ms.begin(); it != ms.end(); ++it)
		*it += 1;
	std::cout << "top: " << ms.top() << std::endl;

	std::cout << "--- STL algorithms on MutantStack ---" << std::endl;
	MutantStack<int>::iterator found = std::find(ms.begin(), ms.end(), 31);
	std::cout << "find 31: " << (found != ms.end() ? "found" : "not found") << std::endl;
	std::cout << "max: " << *std::max_element(ms.begin(), ms.end()) << std::endl;

	std::cout << "--- const iteration on a copy ---" << std::endl;
	const MutantStack<int> copy(ms);
	for (MutantStack<int>::const_iterator it = copy.begin(); it != copy.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	std::cout << "--- assignment is a deep copy ---" << std::endl;
	MutantStack<int> assigned;
	assigned.push(-1);
	assigned = ms;
	ms.pop();
	std::cout << "original size: " << ms.size()
			  << ", assigned size: " << assigned.size() << std::endl;

	std::cout << "--- strings with std::vector underneath ---" << std::endl;
	MutantStack<std::string, std::vector<std::string> > words;
	words.push("mutated");
	words.push("abomination");
	words.push("lives");
	for (MutantStack<std::string, std::vector<std::string> >::iterator it = words.begin();
		 it != words.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	std::cout << "--- empty stack ---" << std::endl;
	MutantStack<int> empty;
	std::cout << "empty: " << empty.empty()
			  << ", begin == end: " << (empty.begin() == empty.end()) << std::endl;
}

int main()
{
	subjectTest();
	listTest();
	extraTests();
	return 0;
}
