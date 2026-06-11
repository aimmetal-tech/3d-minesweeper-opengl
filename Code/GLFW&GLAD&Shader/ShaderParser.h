#ifndef _ShaderParser_H_
#define _ShaderParser_H_

#include<fstream>
#include<sstream>

std::string ShaderParser(std::string& filepath)
{
	std::ifstream fs;
	fs.open(filepath);

	std::string line;
	std::stringstream ss;

	while (std::getline(fs, line))
	{
		ss << line << "\n";
	}

	return ss.str();
}

#endif