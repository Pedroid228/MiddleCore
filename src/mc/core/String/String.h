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
	String(const std::string &str);

private:
	std::string Content;
};
//------------------------------------------------------------------------------------------------------------
} // namespace mc
