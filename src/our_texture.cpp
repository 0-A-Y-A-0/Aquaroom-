#include "our_texture.hpp"
#include <cstdlib> // std::exit

GLuint loadTextureFromFile(const std::string& path)
{
    //we call this function in oninit
    sf::Image img;
    if (!img.loadFromFile(path)) std::exit(1);
    img.flipVertically();

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        img.getSize().x,
        img.getSize().y,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        img.getPixelsPtr()
    );

    glGenerateMipmap(GL_TEXTURE_2D);//we use it for better performance
    return texture;
}

void setTextureWrap(GLint wrapS, GLint wrapT)
{
    //we call this in ondraw it defines if it will repeat it 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
}

void deleteTexture(GLuint& tex)
{
    if (tex != 0)
    {
        //deletes :)
        glDeleteTextures(1, &tex);
        tex = 0;
    }
}
