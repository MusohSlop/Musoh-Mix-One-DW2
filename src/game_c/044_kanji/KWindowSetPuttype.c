#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct WindowIcon {unsigned int font;unsigned char unknown[20];} WindowIcon;
typedef struct WindowExtra {unsigned char unknown[0x271e0];unsigned int put_type;unsigned char unknown1[0x27268-0x271e4];WindowIcon icons[128];} WindowExtra;
extern WindowExtra kc;
void KWindowSetPuttype(unsigned int type){if(type==1||type==2)kc.put_type=type;else kc.put_type=1;}
void KPutsPlconFChg(unsigned int icon,unsigned int font){if(icon<128 && kc.icons[icon].font)kc.icons[icon].font=font;}
unsigned char ToUpper(unsigned char c){if(c>='a'&&c<='z')return c+(unsigned char)('A'-'a');return c;}
#else
typedef struct WindowIcon {unsigned int font;unsigned char unknown[12];} WindowIcon;
typedef struct WindowExtra {unsigned char unknown[0x12de4];unsigned int put_type;unsigned char unknown1[0x98];WindowIcon icons[256];} WindowExtra;
extern WindowExtra kc;
void KWindowSetPuttype(unsigned int type){if(type==1||type==2)kc.put_type=type;else kc.put_type=1;}
void KPutsPlconFChg(unsigned int icon,unsigned int font){if(icon<256 && kc.icons[icon].font)kc.icons[icon].font=font;}
unsigned char ToUpper(unsigned char c){if(c>='a'&&c<='z')return c+(unsigned char)('A'-'a');return c;}
#endif
