#include <filesystem>
#include "mc/core/NativeString/NativeString.h"
#include "mc/core/String/String.h"

namespace mc
{
// Path
//------------------------------------------------------------------------------------------------------------
class Path
{
public:
	Path();

	const String &ToString() const;
	const NativeString &ToNative() const;

private:
	String Content;
	NativeString NativeContent;
};
//------------------------------------------------------------------------------------------------------------
} // namespace mc
