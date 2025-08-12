#include<iostream>
#include<optional>
#include<string>
#include<string_view>
enum Pet{
    dog,
    cat,
    whale,
    pig,
};

constexpr std::string_view getPetName(Pet pet)
{
    switch(pet)
    {
        case cat:   return "cat";
        case dog:   return "dog";
        case whale: return "whale";
        case pig:   return "pig";
        default :   return "???";
    }
}
constexpr std::optional<Pet> getPetFromString(std::string_view sv){
    if(sv == "cat")     return cat;
    if(sv == "dog")     return dog;
    if(sv == "whale")   return whale;
    if(sv == "pig")     return pig;

    return {};
}

std::ostream& operator<<(std::ostream& out,Pet pet)
{
    out << getPetName(pet);
    return out;
}

std::istream& operator>>(std::istream& in,Pet& pet)
{
    std::string s{};
    in >> s;

    std::optional<Pet> match {getPetFromString(s)};
    if(match){
        pet = *match;
        return in;
    }

    in.setstate(std::ios_base::failbit);

    return in;
}
int main()
{
    Pet pet{};
    std::cin >> pet;
    std::cout << pet << std::endl;
    return 0;
}