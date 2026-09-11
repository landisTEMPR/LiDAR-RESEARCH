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
      std::string name;
      int count;
      iss >> name >> count;     // grabs the first word of the line and assigns it to name
                                // then takes the second word and assigns it to count

      PlyElement el;            // creates an element
      el.name = name;           // assigns name from iss to name of element object    
      el.count = count;         // assigns count from iss to count of element object
      m_elements.push_back(el); // adds all elements to the vector of elements
    }
    else if (keyword == "property")
    {
      std::string name;         
      std::string type;
      iss >> type >> name;      // grabs first word, assings to type, assigns second word to name
      PlyProperty p;            // creates property struct
      p.name = name;            // assigns name to name variable of property struct
      p.type = type;            // assigns the type to the type variable of the property struct
      m_elements.back().properties.push_back(p);  // takes that PlyProperty and adds it after all
                                                  // the elements in the vector
    }
    else if (keyword == "end_header")
    {
      return true;
    }
  }
  return false;
}


bool Parser::parseVertices(std::ifstream& file)
{
  std::string
}

