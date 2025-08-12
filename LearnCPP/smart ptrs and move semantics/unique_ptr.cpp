#include<iostream>
#include<memory>
#include<utility>


class Resource{
public:
    Resource(){std::cout << "Resource acquired\n";}
    ~Resource(){std::cout << "Resource destroyed\n";}
};

std::ostream& operator<<(std::ostream& out,const Resource& )
{
    std::cout << "I am a resource";
    return out;
}

void takeOwnership(const Resource* res)
{
    if(res)
        std::cout << *res << "\n";
    else
        std::cout << "No resource\n";
}
int main(){
    // std::unique_ptr<Resource>res1 {new Resource()};
    // std::unique_ptr<Resource>res2{};
    // if(res2)
    //     std::cout << *res2 << std::endl;
    // std::cout << "res1 is : " << (res1 ? "not null" : "null") << std::endl;

    
    // std::cout << "res2 is : " << (res2 ? "not null" : "null") << std::endl;

    // // res2 = res1 copy assignment is not allowed
    // res2 = std::move(res1);

    // std::cout << "Ownership transferred\n";

    // std::cout << "res1 is : " << (res1 ? "not null" : "null") << std::endl;

    
    // std::cout << "res2 is : " << (res2 ? "not null" : "null") 
    // << std::endl;

    // if(res2)
    //     std::cout << *res2 << std::endl;

    auto ptr {std::make_unique<Resource>()};
    takeOwnership(ptr.get());

    std::cout << "Ending\n";
    return 0;
}