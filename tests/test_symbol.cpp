#include "symbol.hpp"
#include <iostream>

int main() {
    SymbolTable t;
    t.begin();
    std::cout << "a: " << t.declare("a") << std::endl;       
    t.begin();
    std::cout << "b: " << t.declare("b") << std::endl;          
    std::cout << "a visible: " << t.find("a") << std::endl;     
    t.end();
    std::cout << "b apres end: " << t.find("b") << std::endl; 
    t.begin();
    std::cout << "c: " << t.declare("c") << std::endl;          
    t.end();
    std::cout << "a doublon: " << t.declare("a") << std::endl;  
    std::cout << "nbvar: " << t.count() << std::endl;           
    return 0;
}