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

	const auto &verts = parser.getVertices();
	std::cout << "Parsed " << verts.size() << " vertices" << std::endl;
	for (size_t i = 0; i < std::min<size_t>(5, verts.size()); ++i)
	{
		std::cout << verts[i].x << ", " << verts[i].y << ", " << verts[i].z
			<< " | rgb(" << (int)verts[i].r << "," << (int)verts[i].g 
			<< "," << (int)verts[i].b << ")" << std::endl;
	}


  return 0;
}
