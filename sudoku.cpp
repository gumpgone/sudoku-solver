#include "sudoku.hpp"


Sudoku::Sudoku()
{
	//allocate lines
	tab_line = new Case*[9];
	for (int i = 0; i < 9; i++)
		tab_line[i] = new Case[9];
	//allocate boxes
	tab_box = new Case*[9];
	for (int i = 0; i < 9; i++)
		tab_box[i] = new Case[9];
}

Sudoku::~Sudoku()
{
	//delocate lines
	for (int i = 0; i < 9; i++)
		delete[] tab_line[i];
	delete[] tab_line;
	//delocate boxes
	for (int i = 0; i < 9; i++)
		delete[] tab_box[i];
	delete[] tab_box;
}

Sudoku::Sudoku(const Sudoku& obj)
{
	*this = obj;
}


Sudoku const &Sudoku::operator=(const Sudoku &obj)
{
	if (this != &obj)
	{
		this->tab_line = copy_tab(obj.tab_line);
		this->tab_box = copy_tab(obj.tab_box);
	}
	return (*this);
}


void Sudoku::init_sudoku(char **av)
{
	this->init_tab_line(av);
	this->init_tab_box(av);
}

void Sudoku::init_tab_line(char **av)
{
	av++;
	int is = -1;
	int js = -1;
	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (strcmp(av[9 * i + j], "x") != 0)
				tab_line[i][j].value = atoi(av[9 * i + j]);
			else
			{
				tab_line[i][j].value = 0;
				tab_line[i][j].x_p = js;
				tab_line[i][j].y_p = is;
				is = i;
				js = j;
			}
			tab_line[i][j].x = j;
			tab_line[i][j].y = i;
		}
	}
}

void Sudoku::init_tab_box(char **av)
{
	av++;
	int l = 0;
	for (int i = 0; i < 9; i++)
	{
		if (i % 3 == 0 && i != 0)
			l++;
		int k = 0;
		for (int j = 0; j < 9; j++)
		{
			if (j % 3 == 0 && j != 0)
				k++;
			if (strcmp(av[(k * 9 + j % 3) + (i * 3) % 9 + (l * 27)], "x") != 0)
				tab_box[i][j].value = atoi(av[(k * 9 + j % 3) + (i * 3) % 9 + (l * 27)]);
			else
				tab_box[i][j].value = 0;
			tab_box[i][j].box = i;
			tab_box[i][j].box_pos = j;
			int *tab = convert_box_2_line(tab_box[i][j]);
			tab_line[tab[0]][tab[1]].box = i;
			tab_line[tab[0]][tab[1]].box_pos = j;
			delete tab;
		}
	}
}


void Sudoku::print_su()
{
	std::cout << "\n\n";
	for (int i = 0; i < 9; i++)
	{
		if (i % 3 == 0)
			std::cout << "--------------------" << std::endl;
		for (int j = 0; j < 9; j++)
		{
			if (j % 3 == 0)
				std::cout << "|";
			if (tab_line[i][j].value == 0)
				std::cout << "  ";
			else
				std::cout << tab_line[i][j].value << " ";
		}
		std::cout << std::endl;
	}
	std::cout << "--------------------" << std::endl;
}

void Sudoku::print_line()
{
	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			std::cout << tab_line[i][j].value << " ";
		}
		std::cout << std::endl;
	}
}

void Sudoku::print_box()
{
	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			std::cout << tab_box[i][j].value << " ";
		}
		std::cout << std::endl;
	}
}

bool Sudoku::isfinish()
{
	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (tab_line[i][j].value == 0)
				return (1);
		}
	}
	return (0);
}

void Sudoku::next_index(int *i, int *j)
{
	int x = 1;

	for (*i = 0; *i < 9; (*i)++)
	{
		for (*j = 0; *j < 9; (*j)++)
		{
			if (tab_line[*i][*j].value == 0)
			{
				x = 0;
				break ;
			}
		}
		if (x == 0)
			break ;
	}
}


int Sudoku::alg()
{
	int i;
	int j;

	this->next_index(&i, &j);	
	if (tab_line[i][j].view == 0)
		check(tab_line[i][j]);

	for (size_t k = 1; k < 10 && tab_line[i][j].view == 0; k++)
	{
		if (!check_in(tab_line[i][j].in, k))
			tab_line[i][j].out.push_back(k);
	}

	if (tab_line[i][j].out.size() > 0)
	{
		tab_line[i][j].value = tab_line[i][j].out[0];
		tab_box[tab_line[i][j].box][tab_line[i][j].box_pos].value = tab_line[i][j].out[0];
	}
	else
	{
		Case *prev;
		tab_line[i][j].in.clear();
		tab_line[i][j].out.clear();
		tab_line[i][j].view = 0;
		if (tab_line[i][j].y_p != -1)
			prev = &tab_line[tab_line[i][j].y_p][tab_line[i][j].x_p];
		else
		{
			std::cout << "!!!!!!!!!sudoku is IMPOSSIBLE !!!" << std::endl;
			return 2;
		}
		prev->value = 0;
		tab_box[prev->box][prev->box_pos].value = 0;
		
		prev->view = 1;
		if (prev->out.size() != 0)
			prev->out.erase(prev->out.begin());
		return 1;
	}
	return 0;
}

//check all number the case can not be
//and add them to std::vector<int> cell.in
void Sudoku::check(Case &cell)
{
	//check line
	for (int i = 0; i < 9; i++)
	{
		if (i != cell.x && tab_line[cell.y][i].value != 0 
			&& !check_in(cell.in, tab_line[cell.y][i].value))
			cell.in.push_back(tab_line[cell.y][i].value);
	}
	//check collumns
	for (int i = 0; i < 9; i++)
	{
		if (i != cell.y && tab_line[i][cell.x].value != 0 
			&& !check_in(cell.in, tab_line[i][cell.x].value))
			cell.in.push_back(tab_line[i][cell.x].value);
	}
	//check box
	for (int i = 0; i < 9; i++)
	{
		if (tab_box[cell.box][i].value != 0 
			&& !check_in(cell.in, tab_box[cell.box][i].value))
			cell.in.push_back(tab_box[cell.box][i].value);
	}
}

void Sudoku::brute_force()
{
	this->print_su();
	int i = 0;
	while (this->isfinish())
	{
		int res = this->alg();
		if (res == 2)
		{
			std::cout << "\n\n\nFINISH\n\n\n";
			return ;
		}
		std::cout << "\n\nI : " << i << std::endl;
		i++;
		this->print_su();
	}
	this->print_su();
}



