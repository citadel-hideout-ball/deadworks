#pragma once
#include <safetyhook.hpp>
#include <cstdint>
#include <cstring>
//#pragma pack(push, 1)
//struct CUserCmdProxy {
//    char pad_0x00[8];         // 0x00
//    uint32_t command_number;  // 0x08 (Used for tick synchronization)
//    char pad_0x0C[20];        // 0x0C
//    uint32_t state_flags;     // 0x20 (Used for analog state/jitter)
//    char pad_0x24[40];        // 0x24
//    uint64_t analog_data_ptr; // 0x48 (Decimal 72: Pointer to movement/aim)
//    char pad_0x50[32];        // 0x50
//    uint64_t buttons_bitmask; // 0x70 (Decimal 112: Jump, Shoot, etc.)
//};
//#pragma pack(pop)
//  CUserCmd layout (from IDA reverse engineering):
//  0x00: vtable ptr (CUserCmdBase/CUserCmd)
//  0x08: int (command tick/state)
//  0x10: CCitadelUserCmdPB (MessageLite-derived, inherits through CUserCmdBaseHost)
//  Total stride: 0xA8 (168 bytes)


namespace deadworks {
namespace hooks {

inline safetyhook::InlineHook g_PuppetBotInsideLlm;
// The global inline hook object for safetyhook



// The hook function prototype mirroring the original signature
char __fastcall Hook_Puppet_bot_inside_llm(__int64 pControllerCtx, __int64 UserCmd, __int64 a3);

} // namespace hooks
} // namespace deadworks