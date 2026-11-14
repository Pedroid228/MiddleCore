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
	Path(const char *path);

	const String &ToString() const;
	const NativeString &ToNative() const;

private:
	mutable bool IsNativeCached = false;
	String Content;
	mutable NativeString NativeContent;
};
//------------------------------------------------------------------------------------------------------------
} // namespace mc
