#pragma once

#include <string>

namespace mc
{
#ifdef _WIN32
    using NativeChar = wchar_t;
#else
    using NativeChar = char;
#endif

using NativeString = std::basic_string<NativeChar>;
}