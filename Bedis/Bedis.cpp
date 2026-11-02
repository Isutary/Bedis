#include <iostream>

#include "Dictionary.h"

int main()
{
    auto a = new Dictionary<int>();

    a->add("1", 10);
    a->add("2", 20);
    a->add("3", 30);
    a->add("4", 40);
    a->remove("2");
    a->print();

    std::cout << std::endl;

    std::cout << "Item: " << a->get("1");
}
