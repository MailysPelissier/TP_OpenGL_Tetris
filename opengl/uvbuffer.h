#ifndef UVBUFFER_H
#define UVBUFFER_H

#include <glm/glm.hpp>
#include <vector>


class UVBuffer
{
private:
    unsigned int m_rendererID;
    unsigned int m_Size;
    unsigned int m_Count;
public:
    UVBuffer(const std::vector<glm::vec2> &coord_2d);
    ~UVBuffer();
    void Bind(int index) const;
    void Unbind() const;
    unsigned int GetCount() const;
    unsigned int GetSize() const;
};


#endif // UVBUFFER_H
