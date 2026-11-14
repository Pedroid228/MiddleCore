#pragma once

#include <string>

namespace mc
{
// String
//------------------------------------------------------------------------------------------------------------
class String
{
public:
	String();
	String(const char *str);
	String(const std::string &str);

	int Len() const;
	const char* CStr() const;

private:
	std::string Content;
};
//------------------------------------------------------------------------------------------------------------
} // namespace mc
