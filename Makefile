NAME = sudoku

SRC =	main.cpp	\
		sudoku.cpp	\
		tool.cpp	\
		Case.cpp	\

OBJ = ${SRC:%.cpp=%.o}

CXX = c++

CPPFLAGS = -Wall -Werror -Wextra -std=c++98

all : ${NAME}

${NAME} :${OBJ}
	${CXX} ${CPPFLAGS} -o ${NAME} ${OBJ}

clean : 
	rm -rf ${OBJ}

fclean : clean 
	rm -f ${NAME}

re : fclean all

.PHONY : all clean fclean re
