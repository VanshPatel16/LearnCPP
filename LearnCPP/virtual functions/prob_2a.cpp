#include<iostream>


class Shape
{
public:
    virtual std::ostream& print(std::ostream& out)const = 0;
    virtual ~Shape(){};

    friend std::ostream& operator<<(std::ostream& out,const Shape& s)
    {
        return s.print(out);
    }
};

class Point
{
private:
	int m_x{};
	int m_y{};

public:
	Point(int x, int y)
		: m_x{ x }, m_y{ y }
	{

	}

	friend std::ostream& operator<<(std::ostream& out, const Point& p)
	{
		return out << "Point(" << p.m_x << ", " << p.m_y << ')';
	}
};
class Triangle : public Shape
{
private:
    Point m_a;
    Point m_b;
    Point m_c;
public:
    Triangle(const Point&a ,const Point&b,const Point& c)
    : m_a {a},m_b{b},m_c{c}
    {

    }

    std::ostream& print(std::ostream&out)const override
    {
        return out << "Triangle(" << m_a << ", " << m_b << ", " << m_c << ")";
    }
};

class Circle : public Shape
{
private:
    
};

int main(){
    return 0;
}