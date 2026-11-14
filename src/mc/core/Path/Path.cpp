#include "Path.h"
#include "windows.h"

namespace mc
{
// Path
//------------------------------------------------------------------------------------------------------------
Path::Path()
{
}
//------------------------------------------------------------------------------------------------------------
Path::Path(const char *path)
: Content(path)
{
}
//------------------------------------------------------------------------------------------------------------
const String &Path::ToString() const
{
    return Content;
}
//------------------------------------------------------------------------------------------------------------
const NativeString &Path::ToNative() const
{
	if (IsNativeCached)
	{
		return NativeContent;
	}

	const int len = Content.Len();
	const char* src = Content.CStr();

	// !!! Understand it
	const int n = MultiByteToWideChar(CP_UTF8, 0, src, len, nullptr, 0);
	NativeContent.resize(n);
	MultiByteToWideChar(CP_UTF8, 0, src, len, NativeContent.data(), n);

	for (wchar_t &sym : NativeContent)
	{
		if (sym == L'/')
		{
			sym = L'\\';
		}
	}

	IsNativeCached = true;

	return NativeContent;
}
//------------------------------------------------------------------------------------------------------------
} // namespace mc
