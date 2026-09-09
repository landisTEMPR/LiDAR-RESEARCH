#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include "parser.h"

const std::string red = "\033[31m";
const std::string green = "\033[32m";
const std::string yellow = "\033[33m";
const std::string reset = "\033[0m";

int main()
{
  std::string file;
  std::cout << "Enter what file (.ply) you would like to parse: ";
  std::cin >> file;
  Parser parser;

  if (!(parser.parse(file)))
  {
    std::cout << red << "[ FAILURE ] " << reset <<  file << " failed to parse!" << std::endl;
  }
  std::cout << green << "[ SUCCESS ] " << reset << file << " parsed successfully! " << std::endl;


  return 0;
}
