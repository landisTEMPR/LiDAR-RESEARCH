#include <iostream>
#include <cstdint>
#include <string>
#include <vector>
#include <fstream> 
#include <sstream>
#include "parser.h"

bool Parser::parse(std::string filename)
{
  std::ifstream file(filename, std::ios::binary);

  if (!file)
  {
    std::cout << "Cannot open: " << filename << std::endl;
    return false;
  }
  
  parseHeader(file);
  return true; 
}


bool Parser::parseHeader(std::ifstream& file)
{
  std::string line;
  while (std::getline(file, line))
  {
    std::istringstream iss(line);
    std::string keyword;
    iss >> keyword;
    if (keyword == "element")
    {
      m_elements.push_back(keyword);
      return true;
    }
    else if (keyword == "property")
    {
    }
    else if (keyword == "end_header")
    {
    }
    return false;
  }
}

