#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

namespace Example
{
	struct TexturedVertex
	{
		glm::vec3 position;
		glm::vec3 color;
		glm::vec2 uv;
	};

	class TexturedShape
	{
	protected:
		int verticesCount = 0;

		GLuint cameraLocation = 0, transformLocation = 0;
		GLuint VAO = 0, VBO = 0;

		GLenum drawMode = GL_TRIANGLES;

	public:
		static GLuint shaderProgram;
		static void compileShapeShader();

		TexturedShape();
		TexturedShape(const std::vector<TexturedVertex>& vertices, GLenum drawMode = GL_TRIANGLES);
		~TexturedShape();

		TexturedShape& operator=(TexturedShape&& other) noexcept;

		void render(const glm::mat4& transform = { 1.0f }, const glm::mat4& camera = { 1.0f }) const;
	};
}