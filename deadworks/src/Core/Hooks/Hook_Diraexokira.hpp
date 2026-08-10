#pragma once

#include <safetyhook.hpp>

namespace deadworks::hooks
{


inline safetyhook::InlineHook g_Diraexokira;

template <typename T>
T __fastcall Hook_Diraexokira(T a, T b, T c);
   


} // namespace hooks
 // namespace deadworks