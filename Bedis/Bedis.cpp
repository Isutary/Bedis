#include <iostream>

#include "Dictionary.h"

void foo(Bedis::Dictionary<int>* a)
{
    a->add("1", 10);
    a->add("2", 20);
    a->add("3", 30);
    a->add("4", 40);
    a->add("5", 50);
    a->add("6", 60);
    a->add("7", 70);
    a->add("8", 80);
}

int main()
{
    auto a = new  Bedis::Dictionary<int>();
    foo(a);

    a->print();

    std::cout << std::endl;

    std::cout << "Item: " << a->get("1");
}
