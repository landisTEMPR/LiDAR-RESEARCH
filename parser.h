#ifndef PARSER_H
#define PARSER_H

#include <cstdint>
#include <string>
#include <vector>
#include <fstream> 

enum class PlyFormat 
{
	Unknown, 
	Ascii,
	BinaryLittleEndian,
	BinaryBigEndian
};

struct PlyProperty
{
  std::string type;                       // "float", "uchar"
  std::string name;                       // "x", "red"
};


struct Vertex
{
  float x, y, z;                          // variables for point cloud
  unsigned char r, g, b, reserved;        // colors for point
};

struct PlyElement
{
  std::string name;                       // "vertex"
  int count;                              // 307200
  std::vector<PlyProperty> properties;    // list of {type, name} pairs
};

class Parser
{
public:
  bool parse(std::string filename);                 // returns if parsing succeeded or failed
  const std::vector<Vertex>& getVertices() const;   // vector of vertices returned to main after
                                                    // getVertices() is called.
private:
  bool parseHeader(std::ifstream& file);
	bool parseVerticesAscii(std::ifstream& file);
	bool parseVerticesBinary(std::ifstream& file);

	std::vector<PlyElement> m_elements;
	std::vector<Vertex> m_vertices;
	PlyFormat m_format = PlyFormat::Unknown;
};

#endif
