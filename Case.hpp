#ifndef CASE_HPP
#define CASE_HPP

#include <iostream>
#include <cctype>
#include <cstring>
#include <cstdlib>
#include <vector>

class Case
{
	public:
		Case();
		~Case();
		Case(const Case& obj);
		Case const &operator=(const Case &obj);

		int value;
		int x;
		int y;
		int x_p;
		int y_p;
		int box;
		int box_pos;
		bool view;
		std::vector<int> in;
		std::vector<int> out;
};

#endif