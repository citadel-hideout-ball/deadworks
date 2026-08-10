#include "Hook_Diraexokira.hpp"

#include "../Deadworks.hpp"

namespace deadworks {
namespace hooks {

template <typename T>
T __fastcall Hook_Diraexokira(T a, T b, T c) {
    auto result = g_Diraexokira.thiscall<T>(a, b, c);
    printf("%p %p %p\n", a, b, c);
    return result;
}
template void *__fastcall Hook_Diraexokira<void *>(
    void *,
    void *,
    void *);
} // namespace hooks
} // namespace deadworks
