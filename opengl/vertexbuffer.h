#ifndef VERTEXBUFFER_H
#define VERTEXBUFFER_H


#include <glm/glm.hpp>
#include <vector>


class VertexBuffer
{
private:
    unsigned int m_rendererID;
    unsigned int m_Size;
    unsigned int m_Count;
public:
    VertexBuffer(const std::vector<glm::vec3> &data);
    ~VertexBuffer();
    void Bind(int index) const;
    void Unbind() const;
    unsigned int GetCount() const;
    unsigned int GetSize() const;
};


#endif // VERTEXBUFFER_H
