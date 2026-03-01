#include "Case.hpp"

Case::Case() : value(0), x(0), y(0), x_p(-1), y_p(-1), box(0), box_pos(0), view(0)
{
}

Case::~Case()
{
}

Case::Case(const Case& obj)
{
	*this = obj;
}

Case const &Case::operator=(const Case &obj)
{
	if (this != &obj)
	{
		this->value = obj.value;
		this->x = obj.x;
		this->y = obj.y;
		this->in = obj.in;
		this->box = obj.box;
	}
	return (*this);
}
