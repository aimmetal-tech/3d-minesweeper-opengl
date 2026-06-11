#ifndef _createShader_H_
#define _createShader_H_

#include<glad/glad.h>
#include<string>
#include"ShaderCompiler.h"

GLuint createShader(std::string& vertShader, std::string& fragShader)
{
	GLuint vsd = ShaderCompiler(GL_VERTEX_SHADER, vertShader);
	GLuint fsd = ShaderCompiler(GL_FRAGMENT_SHADER, fragShader);

	GLuint program = glCreateProgram();
	glAttachShader(program, vsd);
	glAttachShader(program, fsd);
	glLinkProgram(program);

	glDeleteShader(vsd);
	glDeleteShader(fsd);
	return program;
}


#endif