#include "bothook.hpp"
#include <cstdio> // For printf
#include "../Deadworks.hpp"
#include <cstddef>
#include "C:\Program Files (x86)\Steam\steamapps\common\Deadlock\deadworks\protobuf\citadel_usercmd.pb.h"
#include "C:\Program Files (x86)\Steam\steamapps\common\Deadlock\deadworks\protobuf\usercmd.pb.h"
#include "C:\Program Files (x86)\Steam\steamapps\common\Deadlock\deadworks\deadworks\src\SDK\CBaseEntity.hpp"
#include "C:\Program Files (x86)\Steam\steamapps\common\Deadlock\deadworks\deadworks\BotState.hpp"
#include <algorithm>
// CUserCmd layout (from IDA reverse engineering):
// 0x00: vtable ptr (CUserCmdBase/CUserCmd)
// 0x08: int (command tick/state)
// 0x10: CCitadelUserCmdPB (MessageLite-derived, inherits through CUserCmdBaseHost)
// Total stride: 0xA8 (168 bytes)

namespace deadworks {
namespace hooks {

    static constexpr size_t kCUserCmdStride = 0xA8;
static constexpr size_t kProtobufOffset = 0x10;


char __fastcall Hook_Puppet_bot_inside_llm(__int64 pControllerCtx, __int64 UserCmd, __int64 a3) {

    uintptr_t pEntityPointer = *reinterpret_cast<uintptr_t *>(pControllerCtx + 24);
    auto *pEntity = reinterpret_cast<CBaseEntity *>(pEntityPointer);
    int handle = pEntity->GetRefEHandle().GetEntryIndex() - 1;
    // a3 =0x7F800000; //this happens when we mimic so keep it here just for the future
     if (pEntityPointer == 0 || pEntityPointer == (uintptr_t)-4360) {
        return g_PuppetBotInsideLlm.thiscall<char>(pControllerCtx, UserCmd, a3);
    }

     if (deadworks::g_botState.find(handle) == deadworks::g_botState.end()) {
        return g_PuppetBotInsideLlm.thiscall<char>(pControllerCtx, UserCmd, a3);
       
    }


    unsigned char *pCmdBytes = (unsigned char *)UserCmd;
    auto it = deadworks::g_botState.find(handle);
    auto *liveMsg = reinterpret_cast<google::protobuf::MessageLite *>(
        reinterpret_cast<char *>(UserCmd) + 0x10);
    std::string bytes;



    if (it->second[0] == 0 || it->second[0] < 0) {
        deadworks::g_botState.erase(handle);
        return g_PuppetBotInsideLlm.thiscall<char>(pControllerCtx, UserCmd, a3);
    }
    deadworks::g_botState[handle][0] = deadworks::g_botState[handle][0] - 1; // reducing tick
    //static int thrott2le = 0;
    //
    //if (thrott2le++ % 200 == 0) {
    //   
    //    for (size_t i = 0; i < 12; i++) {


    //        printf("Left this loop with the following index %zu %zu\n", deadworks::g_botState[handle][i], i);
    //    }
    
    //}
    unsigned char *pTargetByte_120 = (unsigned char *)(UserCmd + 120); // 8 = alt fire

    *pTargetByte_120 = deadworks::g_botState[handle][1];
    //values_120, values_121, values_124, values_125, values_126, values_127, values_143
     unsigned char *pTargetByte_121 = (unsigned char *)(UserCmd + 121); // 8 = alt fire

    *pTargetByte_121 = deadworks::g_botState[handle][2];

    unsigned char *pTargetByte_124 = (unsigned char *)(UserCmd + 124); // 8 = alt fire

    *pTargetByte_124 = deadworks::g_botState[handle][3];

     unsigned char *pTargetByte_125 = (unsigned char *)(UserCmd + 125);// 8 = alt fire
   
     *pTargetByte_125 = deadworks::g_botState[handle][4];
    
      unsigned char *pTargetByte_126 = (unsigned char *)(UserCmd + 126); // 8 = alt fire

     *pTargetByte_126 = deadworks::g_botState[handle][5];

        unsigned char *pTargetByte_127 = (unsigned char *)(UserCmd + 127); // 8 = alt fire

     *pTargetByte_127 = deadworks::g_botState[handle][6];

     unsigned char *pTargetByte_143 = (unsigned char *)(UserCmd + 143); // 8 = alt fire

     *pTargetByte_143 = deadworks::g_botState[handle][7];

  
   


     liveMsg->SerializeToString(&bytes);
     CCitadelUserCmdPB cmd;
     if (deadworks::g_botState[handle][10] == 1) {
         cmd.mutable_base()->mutable_viewangles()->set_x(float(deadworks::g_botState[handle][8]));
     }

      if (deadworks::g_botState[handle][11] == 1) {
         cmd.mutable_base()->mutable_viewangles()->set_y(float((deadworks::g_botState[handle][9])));
     }
 

      std::string outBytes;
     cmd.SerializeToString(&outBytes);
             liveMsg->ParseFromArray(outBytes.data(), static_cast<int>(outBytes.size()));
        return g_PuppetBotInsideLlm.thiscall<char>(pControllerCtx, UserCmd, a3);
    
}





} // namespace hooks
} // namespace deadworks
