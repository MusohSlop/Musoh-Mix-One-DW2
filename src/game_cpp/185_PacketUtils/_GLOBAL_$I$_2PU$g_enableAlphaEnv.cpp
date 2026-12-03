/* PacketUtils.cpp: static initialization of VIF/GIF state packets. */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;
template <int N> union VifPacket { struct { u32 vif[4]; u64 gif[N]; } fields; u64 words[N+2]; };
template <int N> union GifPacket { struct { u64 gif[N]; } fields; u64 words[N]; };

extern VifPacket<6> _2PU$g_defaultDTHE;
extern GifPacket<4> _2PU$g_disableAlphaEnv;
extern VifPacket<8> _2PU$g_disableZBuffer;
extern VifPacket<8> _2PU$g_enableAlphaEnv;
extern VifPacket<8> _2PU$g_enableAlphaEnv2;
extern VifPacket<10> _2PU$g_setupBattleEvent;
extern GifPacket<8> _2PU$g_setupShadow;

/* (PC: the packets' VIF codes and GIF tags are not written: the list records their drawing-state words, which are read
   by field, legacy slot_F07 and slot_C198) */
extern "C" void _GLOBAL_$I$_2PU$g_enableAlphaEnv(void) {
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    const u64 tag3 = (0x10000000ULL << 32) | 0x8003;
    _2PU$g_enableAlphaEnv.fields.vif[0] = 0;
    _2PU$g_enableAlphaEnv.fields.vif[1] = 0;
    _2PU$g_enableAlphaEnv.fields.vif[2] = 0x13000000;
    _2PU$g_enableAlphaEnv.fields.vif[3] = 0x51000004;
    _2PU$g_enableAlphaEnv.fields.gif[0] = tag3;
    _2PU$g_enableAlphaEnv.fields.gif[1] = 0xE;
#endif
    _2PU$g_enableAlphaEnv.fields.gif[2] = 0x44;
    _2PU$g_enableAlphaEnv.fields.gif[3] = 0x42;
    _2PU$g_enableAlphaEnv.fields.gif[4] = 0x7000D;
    _2PU$g_enableAlphaEnv.fields.gif[5] = 0x47;
    _2PU$g_enableAlphaEnv.fields.gif[6] = 0;
    _2PU$g_enableAlphaEnv.fields.gif[7] = 8;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_enableAlphaEnv2.fields.vif[0] = 0;
    _2PU$g_enableAlphaEnv2.fields.vif[1] = 0;
    _2PU$g_enableAlphaEnv2.fields.vif[2] = 0x13000000;
    _2PU$g_enableAlphaEnv2.fields.vif[3] = 0x51000004;
    _2PU$g_enableAlphaEnv2.fields.gif[0] = tag3;
    _2PU$g_enableAlphaEnv2.fields.gif[1] = 0xE;
#endif
    _2PU$g_enableAlphaEnv2.fields.gif[2] = 0x44;
    _2PU$g_enableAlphaEnv2.fields.gif[3] = 0x42;
    _2PU$g_enableAlphaEnv2.fields.gif[5] = 0x47;
    _2PU$g_enableAlphaEnv2.fields.gif[6] = 0;
    _2PU$g_enableAlphaEnv2.fields.gif[7] = 8;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_disableAlphaEnv.fields.gif[0] = (s64) ((0x10000000ULL << 0x20) | 0x8001);
    _2PU$g_disableAlphaEnv.fields.gif[1] = 0xE;
#endif
    _2PU$g_disableAlphaEnv.fields.gif[2] = 0x7000C;
    _2PU$g_disableAlphaEnv.fields.gif[3] = 0x47;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_disableZBuffer.fields.vif[0] = 0;
    _2PU$g_disableZBuffer.fields.vif[1] = 0;
    _2PU$g_disableZBuffer.fields.vif[2] = 0x13000000;
    _2PU$g_disableZBuffer.fields.vif[3] = 0x51000004;
    _2PU$g_disableZBuffer.fields.gif[0] = tag3;
    _2PU$g_disableZBuffer.fields.gif[1] = 0xE;
#endif
    _2PU$g_disableZBuffer.fields.gif[2] = 0x44;
    _2PU$g_disableZBuffer.fields.gif[3] = 0x42;
    _2PU$g_disableZBuffer.fields.gif[4] = 0xD;
    _2PU$g_disableZBuffer.fields.gif[5] = 0x47;
    _2PU$g_disableZBuffer.fields.gif[6] = 0;
    _2PU$g_disableZBuffer.fields.gif[7] = 8;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_defaultDTHE.fields.vif[0] = 0;
    _2PU$g_defaultDTHE.fields.vif[1] = 0;
    _2PU$g_defaultDTHE.fields.vif[2] = 0x13000000;
    _2PU$g_defaultDTHE.fields.vif[3] = 0x51000003;
    _2PU$g_defaultDTHE.fields.gif[0] = (s64) ((0x10000000ULL << 0x20) | 0x8002);
    _2PU$g_defaultDTHE.fields.gif[1] = 0xE;
#endif
    _2PU$g_defaultDTHE.fields.gif[2] = (s64) ((((0x60712435ULL << 0x10) | 0x7160) << 0x10) | 0x3524);
    _2PU$g_defaultDTHE.fields.gif[3] = 0x44;
    _2PU$g_defaultDTHE.fields.gif[4] = 1;
    _2PU$g_defaultDTHE.fields.gif[5] = 0x45;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_setupShadow.fields.gif[0] = tag3;
    _2PU$g_setupShadow.fields.gif[1] = 0xE;
#endif
    _2PU$g_setupShadow.fields.gif[2] = 0x44;
    _2PU$g_setupShadow.fields.gif[3] = 0x42;
    _2PU$g_setupShadow.fields.gif[4] = 0xC00D;
    _2PU$g_setupShadow.fields.gif[5] = 0x47;
    _2PU$g_setupShadow.fields.gif[6] = 0;
    _2PU$g_setupShadow.fields.gif[7] = 8;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    _2PU$g_setupBattleEvent.fields.vif[0] = 0;
    _2PU$g_setupBattleEvent.fields.vif[1] = 0;
    _2PU$g_setupBattleEvent.fields.vif[2] = 0x13000000;
    _2PU$g_setupBattleEvent.fields.vif[3] = 0x51000005;
    _2PU$g_setupBattleEvent.fields.gif[0] = (s64) ((0x10000000ULL << 0x20) | 0x8004);
    _2PU$g_setupBattleEvent.fields.gif[1] = 0xE;
#endif
    _2PU$g_setupBattleEvent.fields.gif[2] = 0x44;
    _2PU$g_setupBattleEvent.fields.gif[3] = 0x42;
    _2PU$g_setupBattleEvent.fields.gif[4] = 0x7000D;
    _2PU$g_setupBattleEvent.fields.gif[5] = 0x47;
    _2PU$g_setupBattleEvent.fields.gif[6] = (s64) (0x8000ULL << 0x18);
    _2PU$g_setupBattleEvent.fields.gif[7] = 0x3B;
    _2PU$g_setupBattleEvent.fields.gif[8] = 5;
    _2PU$g_setupBattleEvent.fields.gif[9] = 8;
}
