#include<iostream>
#include<string>
#include<algorithm>
class Creature
{
protected:
    std::string m_name{};
    char m_symbol{};
    int m_health{};
    int m_damagePerAttack{};
    int m_gold{};
public:
    Creature(std::string_view name,const char& symbol,const int& health,const int& damagePerAttack,const int& gold)
    :m_name{name},m_symbol{symbol},m_health{health},m_damagePerAttack{damagePerAttack},m_gold{gold}
    {
    }

    const std::string& getName() const{return m_name;}
    char getSymbol()const {return m_symbol;}
    int getHealth()const{return m_health;}
    int getDamagePerAttack()const {return m_damagePerAttack;}
    int getGold()const
    {return m_gold;}

    void reduceHealth(int delta)
    {
        m_health -= std::min(delta,m_health);
    }

    bool isDead() const
    {
        return (m_health == 0);
    }

    void addGold(int delta)
    {
        m_gold += delta;
    }
};

class Player : public Creature{
private:
    int m_level{1};
public:
    Player(std::string_view name)
    :Creature{name,'@',10,1,0}
    {}

    void levelUp()
    {
        m_level += 1;
        m_damagePerAttack += 1;
    }

    int getLevel()const{return m_level;}

    bool hasWon()const
    {
        return (m_level >= 20);
    }
};

class Monster : public Creature
{
public:
    enum Type{
        dragon,
        orc,
        slime,
        max_types,
    };
    
private:
    static inline Creature monsterData[] {
        Creature{"dragon",'d',20,4,100},
        Creature{"orc",'o',4,2,25},
        Creature{"slime",'s',1,1,10}
    };
    static_assert(std::size(monsterData) == max_types);
public:
    Monster(const Type& type) : Creature{monsterData[type]} {
        // switch (type){
        //     case dragon:
        //         Creature("dragon",'D',20,4,100);
        //         return;
        //     case orc :
        //         Creature("orc",'o',4,2,25);
        //         return;
        //     case slime:
        //         Creature("slime",'s',1,1,10);
        //         return;
        //     default:
        //         std::cout << "No Such monster"
            
        // }
    }
};

int main()
{
	// Creature o{ "orc", 'o', 4, 2, 10 };
	// o.addGold(5);
	// o.reduceHealth(1);
	// std::cout << "The " << o.getName() << " has " << o.getHealth() << " health and is carrying " << o.getGold() << " gold.\n";
    // -------------------------------------
    // std::cout << "Enter your name: ";
    // std::string input_name;
    // std::cin >> input_name;
    // std::cout << "Welcome, " << input_name << ".\n";
    // Player p{input_name};
    // std::cout << "You have " << p.getHealth() << " health and are carrying " << p.getGold() << " gold.\n";
    // ----------------------------------------
    Monster m{ Monster::Type::orc };
	std::cout << "A " << m.getName() << " (" << m.getSymbol() << ") was created.\n";
	return 0;
}