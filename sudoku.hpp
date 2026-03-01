#ifndef SUDOKU_HPP
#define SUDOKU_HPP

#include <iostream>
#include <cctype>
#include <cstring>
#include <cstdlib>
#include <vector>

#include "Case.hpp"

class Sudoku
{
	public:
		Sudoku();
		~Sudoku();
		Sudoku(const Sudoku& obj);
		Sudoku const &operator=(const Sudoku &obj);

		void init_sudoku(char **av);
		void init_tab_line(char **av);
		void init_tab_box(char **av);
		void init_set();

		void print_su();
		void print_line();
		void print_box();

		void brute_force();
		bool isfinish();
		int alg();
		void check(Case &cell);
		void next_index(int *i, int *j);
	private:
		Case **tab_line;
		Case **tab_box;
};

bool ft_isdigit(char *str);
int check_av(int ac, char **av);
Case **copy_tab(Case **tab);
bool check_in(std::vector<int> in, int n);
int *convert_box_2_line(Case &box);
bool check_set(std::vector<int*> in, int i, int j);

#endif