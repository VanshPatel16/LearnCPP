#include<iostream>
#include<numeric>
class Point
{
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Point(double x=0.0,double y=0.0,double z=0.0)
    : m_x {x}, m_y{y}, m_z{z}
    {};

    double getX()const{return m_x;}
    double getY()const{return m_y;}
    double getZ()const{return m_z;}

    void print()const
    {
        std::cout << "Point(" << m_x << ", " << m_y << ", " << m_z << ")\n";
    }
    friend std::istream& operator>>(std::istream& in,Point&p);
};

std::ostream& operator<<(std::ostream& out,const Point& p)
{
    out << "Point(" << p.getX() << ", " << p.getY() << ", " << p.getZ() << ")\n";
    return out;
}

std::istream& operator>>(std::istream& in,Point& p)
{
    double x{};
    double y{};
    double z{};

    in >> x >> y >> z;
    if(x < 0 || y < 0 || z < 0)
        in.setstate(std::ios_base::failbit);
    
    p = (in ? Point{x,y,z} : Point{});
    
    return in;
}

class Fraction
{
private:
	int m_numerator{};
	int m_denominator{};

public:
	Fraction(int numerator=0, int denominator=1):
		m_numerator{numerator}, m_denominator{denominator}
	{
		// We put reduce() in the constructor to ensure any new fractions we make get reduced!
		// Any fractions that are overwritten will need to be re-reduced
		reduce();
	}

	void reduce()
	{
		int gcd{ std::gcd(m_numerator, m_denominator) };
		if (gcd)
		{
			m_numerator /= gcd;
			m_denominator /= gcd;
		}
	}

	friend Fraction operator*(const Fraction& f1, const Fraction& f2);
	friend Fraction operator*(const Fraction& f1, int value);
	friend Fraction operator*(int value, const Fraction& f1);
    friend std::ostream& operator<<(std::ostream& out,const Fraction& f);
	void print() const
	{
		std::cout << m_numerator << '/' << m_denominator << '\n';
	}
};

Fraction operator*(const Fraction& f1, const Fraction& f2)
{
	return Fraction { f1.m_numerator * f2.m_numerator, f1.m_denominator * f2.m_denominator };
}

Fraction operator*(const Fraction& f1, int value)
{
	return Fraction { f1.m_numerator * value, f1.m_denominator };
}

Fraction operator*(int value, const Fraction& f1)
{
	return Fraction { f1.m_numerator * value, f1.m_denominator };
}



std::istream& operator>>(std::istream& in,Fraction &f)
{
    int num{},denom{1};
    char dash;
    in >> num >> dash >> denom;
    if(!denom)
        in.setstate(std::ios_base::failbit);
    
    f = {in ? Fraction{num,denom} : Fraction{}};
    return in;
}

std::ostream& operator<<(std::ostream& out,const Fraction& f)
{
    out << f.m_numerator << "/" << f.m_denominator;

    return out;
}


int main(){
    // Point point1 {2.3, 3.9 , 4.234 };
    // std::cout << point1;
    // std::cin >> point1;
    // std::cout << point1;

    Fraction f1{};
	std::cout << "Enter fraction 1: ";
	std::cin >> f1;

	Fraction f2{};
	std::cout << "Enter fraction 2: ";
	std::cin >> f2;

	std::cout << f1 << " * " << f2 << " is " << f1 * f2 << '\n'; // note: The result of f1 * f2 is an r-value
    return 0;
}