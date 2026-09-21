#include "parser.h"
#include <iostream>
#include <sstream>
#include <cstdint>
#include <cstring>

// ---------------------------------------------------------------------------
// Property name -> Vertex field mapping
// ---------------------------------------------------------------------------

enum class VertexField { X, Y, Z, R, G, B, A, Unknown };

static VertexField classifyProperty(const std::string& name)
{
    if (name == "x") return VertexField::X;
    if (name == "y") return VertexField::Y;
    if (name == "z") return VertexField::Z;

    if (name == "red" || name == "r" || name == "diffuse_red")
        return VertexField::R;
    if (name == "green" || name == "g" || name == "diffuse_green")
        return VertexField::G;
    if (name == "blue" || name == "b" || name == "diffuse_blue")
        return VertexField::B;
    if (name == "alpha" || name == "a")
        return VertexField::A;

    return VertexField::Unknown;
}

// Applies a decoded value to the correct Vertex field
static void assignField(Vertex& v, VertexField field, float value)
{
    switch (field)
    {
        case VertexField::X: v.x = value; break;
        case VertexField::Y: v.y = value; break;
        case VertexField::Z: v.z = value; break;
        case VertexField::R: v.r = static_cast<unsigned char>(value); break;
        case VertexField::G: v.g = static_cast<unsigned char>(value); break;
        case VertexField::B: v.b = static_cast<unsigned char>(value); break;
        case VertexField::A: v.reserved = static_cast<unsigned char>(value); break;
        case VertexField::Unknown: break; // consumed, not stored
    }
}

// ---------------------------------------------------------------------------
// Binary type decoding helpers
// ---------------------------------------------------------------------------

// Reads a single property value from a binary stream as a float
static bool readPropertyAsFloat(std::ifstream& file, const std::string& type, float& out)
{
    if (type == "float" || type == "float32")
    {
        float v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = v;
    }
    else if (type == "double" || type == "float64")
    {
        double v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "uchar" || type == "uint8")
    {
        unsigned char v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "char" || type == "int8")
    {
        int8_t v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "short" || type == "int16")
    {
        int16_t v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "ushort" || type == "uint16")
    {
        uint16_t v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "int" || type == "int32")
    {
        int32_t v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else if (type == "uint" || type == "uint32")
    {
        uint32_t v;
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        out = static_cast<float>(v);
    }
    else
    {
        // Unrecognized type: cannot safely advance the stream
        return false;
    }

    return static_cast<bool>(file);
}

// ---------------------------------------------------------------------------
// Parser
// ---------------------------------------------------------------------------

bool Parser::parse(std::string filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
    {
        std::cout << "Cannot open " << filename << std::endl;
        return false;
    }

    if (!parseHeader(file))
    {
        std::cout << "Failed to parse header" << std::endl;
        return false;
    }

    bool ok = false;
    switch (m_format)
    {
        case PlyFormat::Ascii:
            ok = parseVerticesAscii(file);
            break;
        case PlyFormat::BinaryLittleEndian:
            ok = parseVerticesBinary(file);
            break;
        case PlyFormat::BinaryBigEndian:
            std::cout << "Binary big-endian PLY is not supported" << std::endl;
            return false;
        case PlyFormat::Unknown:
        default:
            std::cout << "Unknown or missing PLY format" << std::endl;
            return false;
    }

    if (!ok)
    {
        std::cout << "Failed to parse vertices" << std::endl;
        return false;
    }

    return true;
}

const std::vector<Vertex>& Parser::getVertices() const
{
    return m_vertices;
}

bool Parser::parseHeader(std::ifstream& file)
{
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string keyword;
        iss >> keyword;

        if (keyword == "format")
        {
            std::string formatType;
            iss >> formatType;

            if (formatType == "ascii")
                m_format = PlyFormat::Ascii;
            else if (formatType == "binary_little_endian")
                m_format = PlyFormat::BinaryLittleEndian;
            else if (formatType == "binary_big_endian")
                m_format = PlyFormat::BinaryBigEndian;
            else
                m_format = PlyFormat::Unknown;
        }
        else if (keyword == "element")
        {
            std::string name;
            int count;
            iss >> name >> count; // grabs the first word and assigns it to name
                                  // then takes the second word and assigns it to count

            PlyElement el;         // creates an element
            el.name = name;        // assigns name from iss to name of element object
            el.count = count;      // assigns count from iss to count of element object
            m_elements.push_back(el); // adds all elements to the vector of elements
        }
        else if (keyword == "property")
        {
            if (m_elements.empty())
            {
                std::cout << "property with no preceding element" << std::endl;
                return false;
            }

            std::string name;
            std::string type;
            iss >> type >> name;   // grabs first word, assigns to type, assigns second word to name

            PlyProperty p;         // creates property struct
            p.name = name;         // assigns name to name variable of property struct
            p.type = type;         // assigns the type to the type variable of the property struct
            m_elements.back().properties.push_back(p); // takes that PlyElement and adds it after all
                                                         // the elements in the vector
        }
        else if (keyword == "end_header")
        {
            return true;
        }
    }
    return false;
}

bool Parser::parseVerticesAscii(std::ifstream& file)
{
    const PlyElement* vertexElement = nullptr;
    for (const auto& el : m_elements)
    {
        if (el.name == "vertex")
        {
            vertexElement = &el;
            break;
        }
    }

    if (!vertexElement)
    {
        std::cout << "No vertex element found in header" << std::endl;
        return false;
    }

    m_vertices.reserve(vertexElement->count);

    std::string line;
    for (int i = 0; i < vertexElement->count; ++i)
    {
        if (!std::getline(file, line))
        {
            std::cout << "Unexpected end of file while reading vertex " << i << std::endl;
            return false;
        }

        std::istringstream iss(line);
        Vertex v{};
        v.x = v.y = v.z = 0.0f;
        v.r = v.g = v.b = v.reserved = 0;

        for (const auto& prop : vertexElement->properties)
        {
            float value;
            if (!(iss >> value))
            {
                std::cout << "Malformed vertex line " << i << ": " << line << std::endl;
                return false;
            }

            assignField(v, classifyProperty(prop.name), value);
        }

        m_vertices.push_back(v);
    }

    return true;
}

bool Parser::parseVerticesBinary(std::ifstream& file)
{
    const PlyElement* vertexElement = nullptr;
    for (const auto& el : m_elements)
    {
        if (el.name == "vertex")
        {
            vertexElement = &el;
            break;
        }
    }

    if (!vertexElement)
    {
        std::cout << "No vertex element found in header" << std::endl;
        return false;
    }

    m_vertices.reserve(vertexElement->count);

    for (int i = 0; i < vertexElement->count; ++i)
    {
        Vertex v{};
        v.x = v.y = v.z = 0.0f;
        v.r = v.g = v.b = v.reserved = 0;

        for (const auto& prop : vertexElement->properties)
        {
            float value;
            if (!readPropertyAsFloat(file, prop.type, value))
            {
                std::cout << "Unexpected end of file or unsupported type '"
                          << prop.type << "' while reading vertex " << i << std::endl;
                return false;
            }

            assignField(v, classifyProperty(prop.name), value);
        }

        m_vertices.push_back(v);
    }

    return true;
}
