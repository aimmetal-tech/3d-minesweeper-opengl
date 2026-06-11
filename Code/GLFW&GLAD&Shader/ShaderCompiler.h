#ifndef _ShaderCompiler_H_
#define _ShaderCompiler_H_

#include<glad/glad.h>
#include<string>

GLuint ShaderCompiler(GLuint type, std::string& shader)
{
	GLuint id = glCreateShader(type);
	const char* src = shader.c_str();
	glShaderSource(id, 1, &src, nullptr);
	glCompileShader(id);
	return id;
}

#endif