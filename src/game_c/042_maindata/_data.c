/* Data of 042_maindata.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

#if DW2_REGION == DW2_REGION_FR
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   pc_first_status+0x48: pointer to static DMesPktFont of 076_demomess.c (+0xaf8)
 */

extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION == DW2_REGION_DE
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   pc_first_status+0x48: pointer to static SMStgPkt of 074_stopmess.c (+0xf8)
 */

extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION >= DW2_REGION_EU
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   pc_first_status+0x48: pointer to static _free_buffer of 370_sifrpc.c (+0x1c8)
 */

extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION >= DW2_REGION_US
extern u_char sym__10CBaseScene_m_stageArray[] __asm__("_10CBaseScene$m_stageArray");
#else
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   pc_first_status+0x8c: pointer to static group_def_data of 016_comalgo.c (+0x175c)
 *   pc_first_status+0xdc: pointer to static group_def_data of 016_comalgo.c (+0x175d)
 */

#endif

extern u_int stage_file_name[8];
extern u_int chara_name[256];
extern u_int point_name[25];
extern u_int char_homeland[7];
extern u_int stage_homeland[12];
extern u_int pc_first_status[56];
static u_char general_rank[47];
extern u_int general_name[47];
extern u_int mem_lev_skill_name[4];
extern u_int mem_lev_to[3];
static u_int demo_use_pc_stage[20];
static u_int demo_use_pc_table[20];
extern u_int maindata[4008];
extern u_int general_char[1];
static u_int demo_use_stage_table[2];

/* .data 32 B */
u_int stage_file_name[8] = {
    (u_int)"koukin", (u_int)"koroukan", (u_int)"kanto", (u_int)"chouhan",
    (u_int)"sekiheki", (u_int)"gappi", (u_int)"iryou", (u_int)"gojougen"
};
/* .data 1024 B */
u_int chara_name[256] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Zhao Yun", (u_int)"Guan Yu", (u_int)"Zhang Fei", (u_int)"Xiahou Dun",
    (u_int)"Dian Wei", (u_int)"Xu Zhu", (u_int)"Zhou Yu", (u_int)"Lu Xun",
    (u_int)"Taishi Ci", (u_int)"Diao Chan", (u_int)"Zhuge Liang", (u_int)"Cao Cao",
    (u_int)"Lu Bu", (u_int)"Sun Shang Xiang", (u_int)"Liu Bei", (u_int)"Sun Jian",
    (u_int)"Sun Quan", (u_int)"Dong Zhuo", (u_int)"Yuan Shao", (u_int)"Ma Chao",
    (u_int)"Huang Zhong", (u_int)"Xiahou Yuan", (u_int)"Zhang Liao", (u_int)"Sima Yi",
    (u_int)"Lu Meng", (u_int)"Gan Ning", (u_int)"Jiang Wei", (u_int)"Zhang Jiao",
    (u_int)"Cao Ren", (u_int)"Cheng Pu", (u_int)"Huang Gai", (u_int)"Han Dang",
    (u_int)"Zhang Bao", (u_int)"Zhang Liang", (u_int)"Zhang Man Cheng", (u_int)"Bo Zhang",
    (u_int)"Cao Hong", (u_int)"Yan Liang", (u_int)"Wen Chou", (u_int)"Zhang He",
    (u_int)"Gongsun Zan", (u_int)"Hua Xiong", (u_int)"Xu Rong", (u_int)"Gao Shun",
    (u_int)"Li Ru", (u_int)"Li Jue", (u_int)"Jia Xu", (u_int)"Guo Si",
    (u_int)"Hu Zhen", (u_int)"Xu Huang", (u_int)"Yu Jin", (u_int)"Chun Yuqiong",
    (u_int)"Yue Jin", (u_int)"Li Dian", (u_int)"Xiahou En", (u_int)"Cheng Yu",
    (u_int)"Xun You", (u_int)"Zhou Tai", (u_int)"Ling Tong", (u_int)"Xu Sheng",
    (u_int)"Ding Feng", (u_int)"Pang De", (u_int)"Huang Quan", (u_int)"Guan Xing",
    (u_int)"Zhang Bao", (u_int)"Shamoke", (u_int)"Deng Ai", (u_int)"Zhong Hui",
    (u_int)"Wei Yan", (u_int)"Ma Dai", (u_int)"Guan Suo", (u_int)"Yuan Tan",
    (u_int)"Yuan Xi", (u_int)"Yuan Shang", (u_int)"Ju Shou", (u_int)"Gao Lan",
    (u_int)"Zhao Cen", (u_int)"Niou Fu", (u_int)"Fan Chou", (u_int)"Wang Fang",
    (u_int)"Li Meng", (u_int)"He Jin", (u_int)"Zhu Jun", (u_int)"Lu Zhi",
    (u_int)"Huangfu Song", (u_int)"Zhang Chao", (u_int)"Liu Yan", (u_int)"Zou Jing",
    (u_int)"Cheng Yuanzhi", (u_int)"Deng Mao", (u_int)"Guan Hai", (u_int)"Pei Yuan Shao",
    (u_int)"He Yi", (u_int)"Yan Zheng", (u_int)"Gao Sheng", (u_int)"Liu Yan",
    (u_int)"Song Xian", (u_int)"Wei Xu", (u_int)"Shi Huan", (u_int)"Lu Wei Kuang",
    (u_int)"Xun Chen", (u_int)"Han Meng", (u_int)"Han Xun", (u_int)"Zhou Cang",
    (u_int)"Guan Ping", (u_int)"Sun Qian", (u_int)"Mi Zhu", (u_int)"Mi Fang",
    (u_int)"Liu Feng", (u_int)"Chen Dao", (u_int)"Liao Hua", (u_int)"Liu Qi",
    (u_int)"Cao Pi", (u_int)"Cao Zhang", (u_int)"Zhu Huan", (u_int)"Zhu Ran",
    (u_int)"Jiang Qin", (u_int)"Dong Xi", (u_int)"Pan Zhang", (u_int)"Yan Yan",
    (u_int)"Wu Lan", (u_int)"Lei Tong", (u_int)"Zhang Ji", (u_int)"",
    (u_int)"", (u_int)"Capit. catapulte", (u_int)"Capit. Garde Porte", (u_int)"Garde du corps",
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Zhao Yun", (u_int)"Guan Yu", (u_int)"Zhang Fei", (u_int)"Xiahou Dun",
    (u_int)"Dian Wei", (u_int)"Xu Zhu", (u_int)"Zhou Yu", (u_int)"Lu Xun",
    (u_int)"Taishi Ci", (u_int)"Diao Chan", (u_int)"Zhuge Liang", (u_int)"Cao Cao",
    (u_int)"Lu Bu", (u_int)"Sun Shang Xiang", (u_int)"Liu Bei", (u_int)"Sun Jian",
    (u_int)"Sun Quan", (u_int)"Dong Zhuo", (u_int)"Yuan Shao", (u_int)"Ma Chao",
    (u_int)"Huang Zhong", (u_int)"Xiahou Yuan", (u_int)"Zhang Liao", (u_int)"Sima Yi",
    (u_int)"Lu Meng", (u_int)"Gan Ning", (u_int)"Jiang Wei", (u_int)"Zhang Jiao",
    (u_int)"Cao Ren", (u_int)"Cheng Pu", (u_int)"Huang Gai", (u_int)"Han Dang",
    (u_int)"Zhang Bao", (u_int)"Zhang Liang", (u_int)"Zhang Man Cheng", (u_int)"Bo Zhang",
    (u_int)"Cao Hong", (u_int)"Yan Liang", (u_int)"Wen Chou", (u_int)"Zhang He",
    (u_int)"Gongsun Zan", (u_int)"Hua Xiong", (u_int)"Xu Rong", (u_int)"Gao Shun",
    (u_int)"Li Ru", (u_int)"Li Jue", (u_int)"Jia Xu", (u_int)"Guo Si",
    (u_int)"Hu Zhen", (u_int)"Xu Huang", (u_int)"Yu Jin", (u_int)"Chun Yuqiong",
    (u_int)"Yue Jin", (u_int)"Li Dian", (u_int)"Xiahou En", (u_int)"Cheng Yu",
    (u_int)"Xun You", (u_int)"Zhou Tai", (u_int)"Ling Tong", (u_int)"Xu Sheng",
    (u_int)"Ding Feng", (u_int)"Pang De", (u_int)"Huang Quan", (u_int)"Guan Xing",
    (u_int)"Zhang Bao", (u_int)"Shamoke", (u_int)"Deng Ai", (u_int)"Zhong Hui",
    (u_int)"Wei Yan", (u_int)"Ma Dai", (u_int)"Guan Suo", (u_int)"Yuan Tan",
    (u_int)"Yuan Xi", (u_int)"Yuan Shang", (u_int)"Ju Shou", (u_int)"Gao Lan",
    (u_int)"Zhao Cen", (u_int)"Niou Fu", (u_int)"Fan Chou", (u_int)"Wang Fang",
    (u_int)"Li Meng", (u_int)"He Jin", (u_int)"Zhu Jun", (u_int)"Lu Zhi",
    (u_int)"Huangfu Song", (u_int)"Zhang Chao", (u_int)"Liu Yan", (u_int)"Zou Jing",
    (u_int)"Cheng Yuanzhi", (u_int)"Deng Mao", (u_int)"Guan Hai", (u_int)"Pei Yuan Shao",
    (u_int)"He Yi", (u_int)"Yan Zheng", (u_int)"Gao Sheng", (u_int)"Liu Yan",
    (u_int)"Song Xian", (u_int)"Wei Xu", (u_int)"Shi Huan", (u_int)"Lu Wei Kuang",
    (u_int)"Xun Chen", (u_int)"Han Meng", (u_int)"Han Xun", (u_int)"Zhou Cang",
    (u_int)"Guan Ping", (u_int)"Sun Qian", (u_int)"Mi Zhu", (u_int)"Mi Fang",
    (u_int)"Liu Feng", (u_int)"Chen Dao", (u_int)"Liao Hua", (u_int)"Liu Qi",
    (u_int)"Cao Pi", (u_int)"Cao Zhang", (u_int)"Zhu Huan", (u_int)"Zhu Ran",
    (u_int)"Jiang Qin", (u_int)"Dong Xi", (u_int)"Pan Zhang", (u_int)"Yan Yan",
    (u_int)"Wu Lan", (u_int)"Lei Tong", (u_int)"Zhang Ji", (u_int)"",
    (u_int)"", (u_int)"Katapultf|hrer", (u_int)"Torhauptmann", (u_int)"Leibw{chter",
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Zhao Yun", (u_int)"Guan Yu", (u_int)"Zhang Fei", (u_int)"Xiahou Dun",
    (u_int)"Dian Wei", (u_int)"Xu Zhu", (u_int)"Zhou Yu", (u_int)"Lu Xun",
    (u_int)"Taishi Ci", (u_int)"Diao Chan", (u_int)"Zhuge Liang", (u_int)"Cao Cao",
    (u_int)"Lu Bu", (u_int)"Sun Shang Xiang", (u_int)"Liu Bei", (u_int)"Sun Jian",
    (u_int)"Sun Quan", (u_int)"Dong Zhuo", (u_int)"Yuan Shao", (u_int)"Ma Chao",
    (u_int)"Huang Zhong", (u_int)"Xiahou Yuan", (u_int)"Zhang Liao", (u_int)"Sima Yi",
    (u_int)"Lu Meng", (u_int)"Gan Ning", (u_int)"Jiang Wei", (u_int)"Zhang Jiao",
    (u_int)"Cao Ren", (u_int)"Cheng Pu", (u_int)"Huang Gai", (u_int)"Han Dang",
    (u_int)"Zhang Bao", (u_int)"Zhang Liang", (u_int)"Zhang Man Cheng", (u_int)"Bo Zhang",
    (u_int)"Cao Hong", (u_int)"Yan Liang", (u_int)"Wen Chou", (u_int)"Zhang He",
    (u_int)"Gongsun Zan", (u_int)"Hua Xiong", (u_int)"Xu Rong", (u_int)"Gao Shun",
    (u_int)"Li Ru", (u_int)"Li Jue", (u_int)"Jia Xu", (u_int)"Guo Si",
    (u_int)"Hu Zhen", (u_int)"Xu Huang", (u_int)"Yu Jin", (u_int)"Chun Yuqiong",
    (u_int)"Yue Jin", (u_int)"Li Dian", (u_int)"Xiahou En", (u_int)"Cheng Yu",
    (u_int)"Xun You", (u_int)"Zhou Tai", (u_int)"Ling Tong", (u_int)"Xu Sheng",
    (u_int)"Ding Feng", (u_int)"Pang De", (u_int)"Huang Quan", (u_int)"Guan Xing",
    (u_int)"Zhang Bao", (u_int)"Shamoke", (u_int)"Deng Ai", (u_int)"Zhong Hui",
    (u_int)"Wei Yan", (u_int)"Ma Dai", (u_int)"Guan Suo", (u_int)"Yuan Tan",
    (u_int)"Yuan Xi", (u_int)"Yuan Shang", (u_int)"Ju Shou", (u_int)"Gao Lan",
    (u_int)"Zhao Cen", (u_int)"Niou Fu", (u_int)"Fan Chou", (u_int)"Wang Fang",
    (u_int)"Li Meng", (u_int)"He Jin", (u_int)"Zhu Jun", (u_int)"Lu Zhi",
    (u_int)"Huangfu Song", (u_int)"Zhang Chao", (u_int)"Liu Yan", (u_int)"Zou Jing",
    (u_int)"Cheng Yuanzhi", (u_int)"Deng Mao", (u_int)"Guan Hai", (u_int)"Pei Yuan Shao",
    (u_int)"He Yi", (u_int)"Yan Zheng", (u_int)"Gao Sheng", (u_int)"Liu Yan",
    (u_int)"Song Xian", (u_int)"Wei Xu", (u_int)"Shi Huan", (u_int)"Lu Wei Kuang",
    (u_int)"Xun Chen", (u_int)"Han Meng", (u_int)"Han Xun", (u_int)"Zhou Cang",
    (u_int)"Guan Ping", (u_int)"Sun Qian", (u_int)"Mi Zhu", (u_int)"Mi Fang",
    (u_int)"Liu Feng", (u_int)"Chen Dao", (u_int)"Liao Hua", (u_int)"Liu Qi",
    (u_int)"Cao Pi", (u_int)"Cao Zhang", (u_int)"Zhu Huan", (u_int)"Zhu Ran",
    (u_int)"Jiang Qin", (u_int)"Dong Xi", (u_int)"Pan Zhang", (u_int)"Yan Yan",
    (u_int)"Wu Lan", (u_int)"Lei Tong", (u_int)"Zhang Ji", (u_int)"",
    (u_int)"", (u_int)"Catapult Chief", (u_int)"Gate Captain", (u_int)"Bodyguard",
#else
    (u_int)"\346\342\211_", (u_int)"\212\326\211H", (u_int)"\222\243\224\362", (u_int)"\211\304\214\362\223\325",
    (u_int)"\223T\350\350", (u_int)"\213\226\222\226", (u_int)"\216\374\340\357", (u_int)"\227\244\221\273",
    (u_int)"\221\276\216j\216\234", (u_int)"\346\270\220\344", (u_int)"\217\224\212\213\227\272", (u_int)"\221\202\221\200",
    (u_int)"\230C\225z", (u_int)"\221\267\217\256\215\201", (u_int)"\227\253\224\365", (u_int)"\221\267\214\230",
    (u_int)"\221\267\214\240", (u_int)"\223\237\221\354", (u_int)"\345\315\217\320", (u_int)"\224n\222\264",
    (u_int)"\211\251\222\211", (u_int)"\211\304\214\362\225\243", (u_int)"\222\243\227\311", (u_int)"\216i\224n\234\362",
    (u_int)"\230C\226\326", (u_int)"\212\303\224J", (u_int)"\233I\210\333", (u_int)"\222\243\212p",
    (u_int)"\221\202\220m", (u_int)"\222\366\225\201", (u_int)"\211\251\212W", (u_int)"\212\330\223\226",
    (u_int)"\222\243\225\363", (u_int)"\222\243\227\300", (u_int)"\222\243\231\326\220\254", (u_int)"\224g\215\313",
    (u_int)"\221\202\215^", (u_int)"\212\347\227\307", (u_int)"\225\266\217X", (u_int)"\222\243\215P",
    (u_int)"\214\366\221\267\216Z", (u_int)"\211\330\227Y", (u_int)"\217\231\211h", (u_int)"\215\202\217\207",
    (u_int)"\227\233\216\362", (u_int)"\227\233\212j", (u_int)"\346\311\213\347", (u_int)"\212s\372\366",
    (u_int)"\214\323\347f", (u_int)"\217\231\215W", (u_int)"\230\260\213\326", (u_int)"\217~\230\260\340\371",
    (u_int)"\212y\220i", (u_int)"\227\233\223T", (u_int)"\211\304\214\362\211\266", (u_int)"\222\366\372c",
    (u_int)"\344\244\235\277", (u_int)"\216\374\221\327", (u_int)"\227\275\223\235", (u_int)"\217\231\220\267",
    (u_int)"\222\232\225\362", (u_int)"\226M\223\277", (u_int)"\211\251\214\240", (u_int)"\212\326\213\273",
    (u_int)"\222\243\344\232", (u_int)"\215\271\226\200\236h", (u_int)"\373\271\344\210", (u_int)"\217\337\211\357",
    (u_int)"\351\260\211\204", (u_int)"\224n\221\320", (u_int)"\212\326\215\365", (u_int)"\345\315\346\235",
    (u_int)"\345\315\340\206", (u_int)"\345\315\217\256", (u_int)"\237\234\216\366", (u_int)"\215\202\227\227",
    (u_int)"\346\342\233\250", (u_int)"\213\215\225\343", (u_int)"\236\346\342f", (u_int)"\211\244\225\373",
    (u_int)"\227\233\226\326", (u_int)"\211\275\220i", (u_int)"\216\351\231M", (u_int)"\341\270\220A",
    (u_int)"\215c\225\341\220\223", (u_int)"\222\243\222\264", (u_int)"\227\253\340\201", (u_int)"\347\276\226\365",
    (u_int)"\222\366\211\223\216u", (u_int)"\373\271\226\316", (u_int)"\212\307\210\345", (u_int)"\345\350\214\263\217\320",
    (u_int)"\211\275\213V", (u_int)"\214\265\220\255", (u_int)"\215\202\217\270", (u_int)"\227\253\211\204",
    (u_int)"\221v\214\233", (u_int)"\351\260\221\261", (u_int)"\216j\237\320", (u_int)"\230C\210\320\236D",
    (u_int)"\344\244\373\252", (u_int)"\212\330\226\322", (u_int)"\212\330\344\244", (u_int)"\216\374\221q",
    (u_int)"\212\326\225\275", (u_int)"\221\267\212\243", (u_int)"\342\364\216\261", (u_int)"\342\364\226F",
    (u_int)"\227\253\225\225", (u_int)"\222\302\223\236", (u_int)"\234@\211\273", (u_int)"\227\253\373g",
    (u_int)"\221\202\230\241", (u_int)"\221\202\217\262", (u_int)"\216\351\212\272", (u_int)"\216\351\221R",
    (u_int)"\217\323\213\324", (u_int)"\223\237\217P", (u_int)"\340N\340\366", (u_int)"\214\265\212\347",
    (u_int)"\214\340\227\226", (u_int)"\227\213\223\272", (u_int)"\222\243\215\317", (u_int)"",
    (u_int)"", (u_int)"\224\255\220\316\216\324\225\272\222\267", (u_int)"\213\222\223_\225\272\222\267", (u_int)"\214\354\211q\225\272",
#endif
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Priv\262", (u_int)"Caporal", (u_int)"Sergent", (u_int)"Major",
    (u_int)"Capitaine", (u_int)"Garde", (u_int)"Capitaine de la garde", (u_int)"Femme garde",
    (u_int)"Femme capitaine", (u_int)"Archer 1", (u_int)"Capit. archer 1", (u_int)"Archer 2",
    (u_int)"Capit. archer 2", (u_int)"Arbal\262trier 1", (u_int)"Capit. arbal\262trier 1", (u_int)"Arbal\262trier 2",
    (u_int)"Garde de la porte", (u_int)"Soldat", (u_int)"Capitaine", (u_int)"G\262n\262ral",
    (u_int)"Archer 1", (u_int)"Capit. archer 1", (u_int)"Femme archer 1", (u_int)"Femme capit. archer 1",
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Gefreiter", (u_int)"Obergefreiter", (u_int)"Feldwebel", (u_int)"Major",
    (u_int)"Hauptmann", (u_int)"Wachsoldat", (u_int)"Wachenf|hrer", (u_int)"Wachsoldatin",
    (u_int)"Wachf|hrerin", (u_int)"Bogensch|tze", (u_int)"Erster Bogensch|tze", (u_int)"Bogensch|tze",
    (u_int)"Erster Bogensch|tze", (u_int)"Armbrustsch|tze", (u_int)"Erster Armbrustsch|tze", (u_int)"Arbalester",
    (u_int)"Torwache", (u_int)"Soldat", (u_int)"Hauptmann", (u_int)"General",
    (u_int)"Bogensch|tze", (u_int)"Erster Bogensch|tze", (u_int)"Bogensch|tzin", (u_int)"Erste Bogensch|tzin",
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Private", (u_int)"Corporal", (u_int)"Sergeant", (u_int)"Major",
    (u_int)"Captain", (u_int)"Guard", (u_int)"Guard Captain", (u_int)"Lady Guard",
    (u_int)"Lady Captain", (u_int)"Bowman", (u_int)"First Bow", (u_int)"Archer",
    (u_int)"First Archer", (u_int)"Crossbow", (u_int)"First Crossbow", (u_int)"Arbalester",
    (u_int)"Gate Guard", (u_int)"Trooper", (u_int)"Captain", (u_int)"General",
    (u_int)"Bowman", (u_int)"First Bow", (u_int)"Lady Bowman", (u_int)"First Lady Bow",
#else
    (u_int)"\225\272\221\262", (u_int)"\214\336\222\267", (u_int)"\217Y\222\267", (u_int)"\221\262\224\214",
    (u_int)"\225\224\213\310\217\253", (u_int)"\220e\211q\221\340", (u_int)"\220e\211q\221\340\222\267", (u_int)"\213\337\211q\225\272",
    (u_int)"\213\337\211q\225\272\222\267", (u_int)"\213|\225\272", (u_int)"\213|\225\272\222\267", (u_int)"\213\255\213|\225\272",
    (u_int)"\213\255\213|\225\272\222\267", (u_int)"\234W\225\272", (u_int)"\234W\225\272\222\267", (u_int)"\230A\234W\225\272",
    (u_int)"\213\222\223_\225\272", (u_int)"\211\251\213\320\225\272", (u_int)"\211\251\213\320\225\272\222\267", (u_int)"\211\251\213\320\217\253",
    (u_int)"\211\251\213\320\213|\225\272", (u_int)"\211\251\213\320\213|\225\272\222\267", (u_int)"\213\337\211q\213|\225\272", (u_int)"\213\337\211q\213|\225\272\222\267",
#endif
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)""
};
/* .data 100 B */
u_int point_name[25] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Porte Nord", (u_int)"Porte Ouest", (u_int)"Porte Sud", (u_int)"Porte du Vent",
    (u_int)"Porte de l'Eclair", (u_int)"Passe de la Porte de Fer", (u_int)"Passe de Fan Shui", (u_int)"Passe de Hu Lao",
    (u_int)"Forteresse de Qinglong", (u_int)"Forteresse de Baihu", (u_int)"Forteresse de Zhuque", (u_int)"Forteresse de Xuanwu",
    (u_int)"Porte de la forteresse de Yan Jin", (u_int)"Porte ext\262rieure de Wu Chao", (u_int)"Forteresse de Wu Chao", (u_int)"Forteresse centrale",
    (u_int)"He Fei, Porte Ouest ext\262rieure", (u_int)"He Fei, Porte Sud ext\262rieure", (u_int)"He Fei, Porte Ouest int\262rieure", (u_int)"He Fei, Pote Sud int\262rieure",
    (u_int)"Wu Zhang, Forteresse Ouest", (u_int)"Wu Zhang, Forteresse est", (u_int)"Wu Zhang, Porte Ouest", (u_int)"Wu Zhang, Porte Est",
    (u_int)"Porte du Dragon"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Nordtor", (u_int)"Westtor", (u_int)"S|dtor", (u_int)"Windtor",
    (u_int)"Blitztor", (u_int)"Eisentorpass", (u_int)"Fan-Shui-Tor", (u_int)"Hu-Lao-Tor",
    (u_int)"Qinglong-Festung", (u_int)"Baihu-Festung", (u_int)"Zhuque-Festung", (u_int)"Xuanwu-Festung",
    (u_int)"Yan-Jin-Festungstor", (u_int)"Wu-Chao-Au_entor", (u_int)"Wu Chao-Festung", (u_int)"Zentrale Festung",
    (u_int)"He Fei, [u_eres Westtor", (u_int)"He Fei, [u_eres S|dttor", (u_int)"He Fei, Inneres Westtor", (u_int)"He Fei, Inneres S|dttor",
    (u_int)"Wu Zhang, Westliche Festung", (u_int)"Wu Zhang, ]stliche Festung", (u_int)"Wu Zhang, Westtor", (u_int)"Wu Zhang, Osttor",
    (u_int)"Drachentor"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"North Gate", (u_int)"West Gate", (u_int)"South Gate", (u_int)"Wind Gate",
    (u_int)"Lightning Gate", (u_int)"Iron Gate Pass", (u_int)"Fan Shui Gate", (u_int)"Hu Lao Gate",
    (u_int)"Qinglong Stronghold", (u_int)"Baihu Stronghold", (u_int)"Zhuque Stronghold", (u_int)"Xuanwu Stronghold",
    (u_int)"Yan Jin Stronghold Gate", (u_int)"Wu Chao Outer Gate", (u_int)"Wu Chao Stronghold", (u_int)"Central Stronghold",
    (u_int)"He Fei, Outer West Gate", (u_int)"He Fei, Outer South Gate", (u_int)"He Fei, Inner West Gate", (u_int)"He Fei, Inner South Gate",
    (u_int)"Wu Zhang, West Stronghold", (u_int)"Wu Zhang, East Stronghold", (u_int)"Wu Zhang, West Gate", (u_int)"Wu Zhang, East Gate",
    (u_int)"Dragon Gate"
#else
    (u_int)"\226k\226\345", (u_int)"\220\274\226\345", (u_int)"\223\354\226\345", (u_int)"\225\227\220_\226\345",
    (u_int)"\227\213\220_\226\345", (u_int)"\223S\226\345\213\254", (u_int)"\372\366\220\205\212\326", (u_int)"\214\325\230S\212\326",
    (u_int)"\220\302\227\264\215\324", (u_int)"\224\222\214\325\215\324", (u_int)"\216\351\220\235\215\324", (u_int)"\214\272\225\220\215\324",
    (u_int)"\211\204\222\303\215\324\226\345", (u_int)"\211G\221\203\212O\226\345", (u_int)"\211G\221\203\215\324", (u_int)"\222\206\211\233\215\324",
    (u_int)"\215\207\224\354\217\351\220\274\212O\226\345", (u_int)"\215\207\224\354\217\351\223\354\212O\226\345", (u_int)"\215\207\224\354\217\351\220\274\223\340\226\345", (u_int)"\215\207\224\354\217\351\223\354\223\340\226\345",
    (u_int)"\214\334\217\344\214\264\220\274\215\324", (u_int)"\214\334\217\344\214\264\223\214\215\324", (u_int)"\214\334\217\344\214\264\220\274\226\345", (u_int)"\214\334\217\344\214\264\223\214\226\345",
    (u_int)"\211\347\227\264\226\345"
#endif
};
/* .data 28 B */
u_int char_homeland[7] = {
    0x00020202, 0x01010000, 0x00020301, 0x01020103,
    0x02040301, 0x00000002, 0x05020101
};
/* .data 48 B */
u_int stage_homeland[12] = {
    0x02000000, 0x00000102, 0x02000100, 0x02020200,
    0x02010201, 0x02020200, 0x02020001, 0x00010202,
    0x02020202, 0x02010002, 0x02010202, 0x02020200
};
/* .data 224 B */
u_int pc_first_status[56] = {
    0x006100f0, 0x00000059, 0x00620118, 0x00000054,
    0x00630118, 0x00000053, 0x006100fa, 0x00000058,
    0x0062010e, 0x00000055, 0x00630118, 0x00000053,
    0x005a00dc, 0x00000062, 0x005d00c8, 0x00000061,
    0x00610104, 0x00000057, 0x005000c8, 0x0000006e,
    0x005a00c8, 0x00000064, 0x005d00f0, 0x000a0062,
    0x0080012c, 0x00140080, 0x005e00c8, 0x00000060,
    0x005800dc, 0x0001005a, 0x005d00fa, 0x0004005c,
    0x005c00e6, 0x0004005a, 0x005c0104, 0x003c005c,
    0x005800dc, 0x0014005a, 0x006200fa, 0x00000057,
    0x005f00dc, 0x0000005d, 0x005f00fa, 0x0000005a,
    0x005e00f0, 0x0000005c, 0x005900dc, 0x00000063,
    0x005c00dc, 0x00000060, 0x006200f0, 0x00000058,
    0x005e00dc, 0x0000005e, 0x005300f0, 0x003c005d
};
/* .data 47 B */
static u_char general_rank[47] = {
    0x10, 0x10, 0x0f, 0x0f, 0x0f, 0x0e, 0x0e, 0x0e, 0x0e, 0x0d, 0x0d, 0x0d,
    0x0d, 0x0c, 0x0c, 0x0c, 0x0c, 0x0b, 0x0b, 0x0b, 0x0b, 0x0a, 0x0a, 0x0a,
    0x0a, 0x09, 0x09, 0x09, 0x09, 0x08, 0x08, 0x07, 0x07, 0x06, 0x06, 0x05,
    0x05, 0x04, 0x04, 0x03, 0x03, 0x02, 0x02, 0x02, 0x02, 0x01, 0x00
};
/* .data 188 B */
u_int general_name[47] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Grand", (u_int)"Seigneur", (u_int)"Cavalier", (u_int)"Chars",
    (u_int)"Environs", (u_int)"1er Est", (u_int)"1er Sud", (u_int)"1er Ouest",
    (u_int)"1er Nord", (u_int)"2\263me Est", (u_int)"2\263me Sud", (u_int)"2\263me Ouest",
    (u_int)"2\263me Nord", (u_int)"3\263me Est", (u_int)"3\263me Sud", (u_int)"3\263me Ouest",
    (u_int)"3\263me Nord", (u_int)"4\263me Est", (u_int)"4\263me Sud", (u_int)"4\263me Ouest",
    (u_int)"4\263me Nord", (u_int)"Gauche", (u_int)"Droite", (u_int)"Avant",
    (u_int)"Arri\263re", (u_int)"1er Elites", (u_int)"2\263me Elites", (u_int)"3\263me Elites",
    (u_int)"4\263me Elites", (u_int)"1er Lanciers", (u_int)"2\263me Lanciers", (u_int)"3\263me Lanciers",
    (u_int)"4\263me Lanciers", (u_int)"1er Cavalerie", (u_int)"2\263me Cavalerie", (u_int)"3\263me Cavalerie",
    (u_int)"4\263me Cavalerie", (u_int)"1er Piquiers", (u_int)"2\263me Piquiers", (u_int)"3\263me Piquiers",
    (u_int)"4\263me Piquiers", (u_int)"1er Infanterie", (u_int)"2\263me Infanterie", (u_int)"3\263me Infanterie",
    (u_int)"4\263me Infanterie", (u_int)"Sous", (u_int)""
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Obergeneral", (u_int)"F|rst", (u_int)"Ritter", (u_int)"Streitwagen",
    (u_int)"Vorhut", (u_int)"1. Ost", (u_int)"1. S|d", (u_int)"1. West",
    (u_int)"1. Nord", (u_int)"2. Ost", (u_int)"2. S|d", (u_int)"2. West",
    (u_int)"2. Nord", (u_int)"3. Ost", (u_int)"3. S|d", (u_int)"3. West",
    (u_int)"3. Nord", (u_int)"4. Ost", (u_int)"4. S|d", (u_int)"4. West",
    (u_int)"4. Nord", (u_int)"Links", (u_int)"Rechts", (u_int)"Vorderseite",
    (u_int)"R|ckseite", (u_int)"1. Elite", (u_int)"2. Elite", (u_int)"3. Elite",
    (u_int)"4. Elite", (u_int)"1. Lanzen", (u_int)"2. Lanzen", (u_int)"3. Lanzen",
    (u_int)"4. Lanzen", (u_int)"1. Kavallerie", (u_int)"2. Kavallerie", (u_int)"3. Kavallerie",
    (u_int)"4. Kavallerie", (u_int)"1. Speer", (u_int)"2. Speer", (u_int)"3. Speer",
    (u_int)"4. Speer", (u_int)"1. Infanterie", (u_int)"2. Infanterie", (u_int)"3. Infanterie",
    (u_int)"4. Infanterie", (u_int)"Untergeneral", (u_int)""
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Grand", (u_int)"Lord", (u_int)"Knight", (u_int)"Chariot",
    (u_int)"Perimeter", (u_int)"1st East", (u_int)"1st South", (u_int)"1st West",
    (u_int)"1st North", (u_int)"2nd East", (u_int)"2nd South", (u_int)"2nd West",
    (u_int)"2nd North", (u_int)"3rd East", (u_int)"3rd South", (u_int)"3rd West",
    (u_int)"3rd North", (u_int)"4th East", (u_int)"4th South", (u_int)"4th West",
    (u_int)"4th North", (u_int)"Left", (u_int)"Right", (u_int)"Front",
    (u_int)"Rear", (u_int)"1st Elite", (u_int)"2nd Elite", (u_int)"3rd Elite",
    (u_int)"4th Elite", (u_int)"1st Lance", (u_int)"2nd Lance", (u_int)"3rd Lance",
    (u_int)"4th Lance", (u_int)"1st Horse", (u_int)"2nd Horse", (u_int)"3rd Horse",
    (u_int)"4th Horse", (u_int)"1st Spear", (u_int)"2nd Spear", (u_int)"3rd Spear",
    (u_int)"4th Spear", (u_int)"1st Foot", (u_int)"2nd Foot", (u_int)"3rd Foot",
    (u_int)"4th Foot", (u_int)"Sub", (u_int)""
#else
    (u_int)"\221\345", (u_int)"\223V\214\366", (u_int)"\351~\213R", (u_int)"\216\324\213R",
    (u_int)"\211q", (u_int)"\220\252\223\214", (u_int)"\220\252\223\354", (u_int)"\220\252\220\274",
    (u_int)"\220\252\226k", (u_int)"\222\301\223\214", (u_int)"\222\301\223\354", (u_int)"\222\301\220\274",
    (u_int)"\222\301\226k", (u_int)"\210\300\223\214", (u_int)"\210\300\223\354", (u_int)"\210\300\220\274",
    (u_int)"\210\300\226k", (u_int)"\225\275\223\214", (u_int)"\225\275\223\354", (u_int)"\225\275\220\274",
    (u_int)"\225\275\226k", (u_int)"\215\266", (u_int)"\211E", (u_int)"\221O",
    (u_int)"\214\343", (u_int)"\220\252\227\270", (u_int)"\222\301\214R", (u_int)"\210\300\211\223",
    (u_int)"\225\343\215\221", (u_int)"\214\232\210\320", (u_int)"\214\232\225\220", (u_int)"\220U\210\320",
    (u_int)"\220U\225\220", (u_int)"\225\261\210\320", (u_int)"\225\261\225\220", (u_int)"\227g\210\320",
    (u_int)"\227g\225\220", (u_int)"\217\272\225\220", (u_int)"\217\272\225\266", (u_int)"\223\242\213t",
    (u_int)"\224j\227\270", (u_int)"\210\320\223\214", (u_int)"\210\320\223\354", (u_int)"\210\320\220\274",
    (u_int)"\210\320\226k", (u_int)"\225\316", (u_int)""
#endif
};
/* .data 16 B */
u_int mem_lev_skill_name[4] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Fantassin", (u_int)"Combattants", (u_int)"Guerriers", (u_int)"Elite"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Soldaten", (u_int)"K{mpfer", (u_int)"Krieger", (u_int)"Elite"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Peon", (u_int)"Fighters", (u_int)"Warriors", (u_int)"Elite"
#else
    (u_int)"\216G\225\272", (u_int)"\213\255\216\322", (u_int)"\222B\220l", (u_int)"\217C\227\205"
#endif
};
/* .data 12 B */
u_int mem_lev_to[3] = {
    0xca101cc8, 0x1dcb101f, 0x1125cd11
};
/* .data 80 B */
static u_int demo_use_pc_stage[20] = {
    0x01020009, 0x06050403, 0x00090d07, 0x04030102,
    0x0d070605, 0x00000000, 0x00000000, 0x02040000,
    0x00050401, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000601
};
/* .data 80 B */
static u_int demo_use_pc_table[20] = {
    0x01010101, 0x01010101, 0x01010101, 0x01010101,
    0x01010101, 0x01010101, 0x01010101, 0x01010101,
    0x01010101, 0x01010101, 0x01010101, 0x01010101,
    0x01010101, 0x01010101, 0x01010101, 0x01010101,
    0x01010101, 0x01010101, 0x01010101, 0x01010101
};
/* .data 16032 B */
u_int maindata[4008] = {
    0
};
/* .sdata 4 B */
u_int general_char[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"G\262n\262ral"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"General"
#else
    (u_int)"\217\253\214R"
#endif
};
/* .sdata 8 B */
static u_int demo_use_stage_table[2] = {
    0x01010101, 0x01010101
};
