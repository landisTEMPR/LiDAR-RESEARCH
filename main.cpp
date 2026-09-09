#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include "parser.h"

int main()
{
  std::string file;
  std::cin >> file;
  Parser parser;
  parser.parse(file);

  return 0;
}
