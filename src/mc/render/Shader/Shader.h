#include "mc/core/String/String.h"
#include "mc/core/Path/Path.h"

namespace mc::render
{
// Shader
//------------------------------------------------------------------------------------------------------------
class Shader
{
public:
	Shader(const mc::Path &vertexPath, const mc::Path &fragmentPath);

	unsigned int ID;

private:
	int CreateShader(bool isVertex, const mc::Path &sourcePath);
	int CreateProgram(unsigned int vertexShader, unsigned int fragmentShader);
};
//------------------------------------------------------------------------------------------------------------
}// namespace mc::render
