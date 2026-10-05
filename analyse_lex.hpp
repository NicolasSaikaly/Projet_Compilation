#ifndef ANALYSE_EX_HPP
#define ANALYSE_EX_HPP

#include <string>
#include "token.hpp"

extern Token tokenCourant;

void init(const std::string& code);
void next();
int check(int type);
void accept(int type);

#endif