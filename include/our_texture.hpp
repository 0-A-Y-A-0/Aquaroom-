#pragma once

#include <glad/glad.h>
#include <SFML/Graphics.hpp>
#include <string>

// Loads an image using SFML, flips vertically, uploads it as OpenGL texture, generates mipmaps.
// Returns the OpenGL texture ID (GLuint). Exits on failure (same behavior as your code).
GLuint loadTextureFromFile(const std::string& path);

// Sets wrap mode (repeat / clamp) for the currently bound GL_TEXTURE_2D texture.
void setTextureWrap(GLint wrapS, GLint wrapT);

// Deletes an OpenGL texture (wrapper for glDeleteTextures).
void deleteTexture(GLuint& tex);
