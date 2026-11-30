#pragma once

using namespace std;

#pragma warning(push, 3)

#include <algorithm>
#include <cassert>
#include <cctype>           // isdigit
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_set>
#include <vector>

#pragma warning( pop )

#pragma warning(disable:4820) // padding
#pragma warning(disable:4514) // unreferenced inline function has been removed
#pragma warning(disable:4626) // assignment operator was implicitly defined as deleted
#pragma warning(disable:4710) // not inline warning
#pragma warning(disable:4711) // inline warning
#pragma warning(disable:4820) // padding
#pragma warning(disable:5027) // move assignment operator was implicitly defined as deleted
#pragma warning(disable:5045) // Compiler will insert Spectre mitigation for memory load if / Qspectre switch specified

typedef unsigned int uint;

#include "AocLib.h"
#include "matrix.h"

