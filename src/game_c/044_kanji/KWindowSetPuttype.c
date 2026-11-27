#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
typedef struct WindowIcon {unsigned int font;unsigned char unknown[20];} WindowIcon;
typedef struct WindowExtra {unsigned char unknown[KCO(0x271e0)];unsigned int put_type;unsigned char unknown1[KCO(0x27268)-KCO(0x271e4)];WindowIcon icons[128];} WindowExtra;
extern WindowExtra kc;
void KWindowSetPuttype(unsigned int type){if(type==1||type==2)kc.put_type=type;else kc.put_type=1;}
void KPutsPlconFChg(unsigned int icon,unsigned int font){if(icon<128 && kc.icons[icon].font)kc.icons[icon].font=font;}
#if DW2_REGION >= DW2_REGION_EU
/* EU: also maps { } | and two Latin-1 codes (0xbb, 0xb2) */
unsigned char ToUpper(unsigned char c){unsigned char r=c;if(c>='a'&&c<='z')return c+(unsigned char)('A'-'a');if(c=='{')return '[';if(c=='}')return ']';if(c=='|')return '^';if(c==0xbb)return 0xc3;if(c==0xb2)r=0xc4;return r;}
#else
unsigned char ToUpper(unsigned char c){if(c>='a'&&c<='z')return c+(unsigned char)('A'-'a');return c;}
#endif
#else
typedef struct WindowIcon {unsigned int font;unsigned char unknown[12];} WindowIcon;
typedef struct WindowExtra {unsigned char unknown[0x12de4];unsigned int put_type;unsigned char unknown1[0x98];WindowIcon icons[256];} WindowExtra;
extern WindowExtra kc;
void KWindowSetPuttype(unsigned int type){if(type==1||type==2)kc.put_type=type;else kc.put_type=1;}
void KPutsPlconFChg(unsigned int icon,unsigned int font){if(icon<256 && kc.icons[icon].font)kc.icons[icon].font=font;}
unsigned char ToUpper(unsigned char c){if(c>='a'&&c<='z')return c+(unsigned char)('A'-'a');return c;}
#endif
