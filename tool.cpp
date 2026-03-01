#include "sudoku.hpp"

bool ft_isdigit(char *str)
{
	for (int i = 0; str[i]; i++)
	{
		if (str[i] < '0' || str[i] > '9')
			return 0;
	}
	return 1;
}

int check_av(int ac, char **av)
{
	for (int i = 1; i < ac; i++)
	{
		if (!ft_isdigit(av[i]))
		{
			if (strcmp(av[i], "x") != 0)
			{
				std::cerr << "\033[31m not good caractere used : " << av[i] << "\033[0m" << std::endl; 
				return 1;
			}
		}
	}
	return 0;
}

Case **copy_tab(Case **tab)
{
	Case **copy = new Case*[9];
	for (int i = 0; i < 9; i++)
		copy[i] = new Case[9];

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			copy[i][j] = tab[i][j];
		}
	}
	return (copy);
}

bool check_in(std::vector<int> in, int n)
{
	for (size_t i = 0; i < in.size(); i++)
	{
		if (i >= 9)
			std::cerr << "more than 9 elements in vector" << std::endl;
		if (in[i] == n)
			return (1);
	}
	return (0);
}

bool check_set(std::vector<int*> set, int i, int j)
{
	for (size_t l = 0; l < set.size(); l++)
	{
		if (set[l][0] == i && set[l][1] == j)
			return 1;
	}
	return 0;
}

int *convert_box_2_line(Case &box)
{
	int *tab = new int[2];
	tab[0] = (box.box / 3) * 3 + box.box_pos / 3;
	tab[1] = (box.box % 3) * 3 + (box.box_pos % 3);
	return (tab);
}
