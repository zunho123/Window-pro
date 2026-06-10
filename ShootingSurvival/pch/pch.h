#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN


#include <cassert>

// C++ Standard Libraries
#include <string>
#include <format>
#include <filesystem>
#include <fstream>

#include <bit>
#include <bitset>
#include <variant>
#include <algorithm>
#include <utility>
#include <optional>
#include <functional>

#include <random>
// Memory Management
#include <memory>

// Data Structures
#include <array>
#include <tuple>
#include <queue>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include <ranges>
#include <span>


// SFINAE + Concepts
#include <type_traits>
#include <concepts>

// Math
// #include <stdfloat>
#include <numbers>
#include <cmath>

// Intel CPU Intrinsic
#include <immintrin.h>

// Windows Library
#include <Windows.h>

// timeBeginPeriod
#pragma comment(lib, "winmm.lib")
#include <mmsystem.h>

// AlphaBlend
#pragma comment(lib, "msimg32.lib")
// Windows Imaging Component
#pragma comment(lib, "windowscodecs.lib")
#include <wincodec.h>
#include <wrl.h>

// FMOD Library
#pragma comment (lib, "fmod_vc.lib")
#include <fmod/fmod.hpp>
#include <fmod/fmod_errors.h>

// User Libraries
#include "external/inc/Geometry/Vector2.h"
#include "external/inc/Geometry/Rect2.h"

// User Core Libraries
#include "Utils/Types.h"
#include "Utils/Handle.h"
#include "Utils/Helper.h"

static inline std::random_device rd;
static inline std::default_random_engine dre{ rd() };