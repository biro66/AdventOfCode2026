// pch.h: This is a precompiled header file.
// Files listed below are compiled only once, improving build performance for future builds.
// This also affects IntelliSense performance, including code completion and many code browsing features.
// However, files listed here are ALL re-compiled if any one of them is updated between builds.
// Do not add files here that you will be updating frequently as this negates the performance advantage.

#ifndef PCH_H
#define PCH_H

using namespace std;

#pragma warning(push, 3)

#pragma warning(disable:4820) // padding

#include <algorithm>
#include <cassert>
#include <cctype>        // isdigit
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

#pragma warning(pop)

#pragma warning(disable:4464) // relative include path contains '..'
#pragma warning(disable:4514) // inline removed
#pragma warning(disable:4820) // padding
#pragma warning(disable:5039) // throw
#pragma warning(disable:5045) // feeds call6

#include "..\AocCpp2026\AocLib.h"

#endif //PCH_H
