#ifndef TEXTURE_H
#define TEXTURE_H

#include <iostream>


class Texture
{
private:
    unsigned int m_rendererID;
    std::string m_FilePath;
    unsigned char* m_LocalBuffer;
    int m_BPP;
    int m_Width;
    int m_Height;
public:
    Texture(const std::string &path);
    ~Texture();
    void Bind(unsigned int slot = 0) const;
    void Unbind() const;
    int GetWidth() const;
    int GetHeight() const;
};


#endif // TEXTURE_H
