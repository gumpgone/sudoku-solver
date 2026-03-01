#include "sudoku.hpp"
#include <sys/time.h>
#include <iomanip>

int main(int ac, char **av)
{
	timeval t1, t2;
    gettimeofday(&t1, NULL);
	Sudoku sudo;
	if (ac != 82)
	{
		std::cerr << "\033[31mNot enough arguments 81 numbers are needed\nfor empty case leave an x follow by a space\033[0m" << std::endl;
		return 1;
	}
	if (check_av(ac, av))
		return 1;
	sudo.init_sudoku(av);
	std::cout << "\nSUDOKU";
	sudo.print_su();
	std::cout << "\nSUDOKU LINE\n\n";
	sudo.print_line();
	std::cout << "\nSUDOKU BOX\n\n";
	sudo.print_box();

	sudo.brute_force();

	std::cout << "\n\n";
	gettimeofday(&t2, NULL);
    long seconds = t2.tv_sec - t1.tv_sec;
    long usec = t2.tv_usec - t1.tv_usec;
    if (usec < 0) { seconds -= 1; usec += 1000000; }
    double elapsed = seconds + usec / 1000000.0;
	std::cout << std::fixed << std::setprecision(3) << "FINISH SUDOKU SOLVE IN " << elapsed << " S" << std::endl;
	return 0;
}