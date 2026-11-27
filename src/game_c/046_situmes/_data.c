/* Data of 046_situmes.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

#if DW2_REGION >= DW2_REGION_US
extern u_char OptionOpEdCommonPut[];
extern u_char qsort[];
#else
extern u_char OptionOpEdInput[];
extern u_char _dtoa_r[];
#endif

static u_int situation_message[236];
static u_int name_table[5];
static u_int situ_mes_data[354];
extern u_int scenario_data[544];
#if DW2_REGION >= DW2_REGION_US
extern u_int situ_save_data[204];
extern u_int situation_data[574];
static u_char situ_name_work[24];
static u_char situ_message_work[256];
#else
extern u_int situ_save_data[272];
extern u_int situation_data[644];
#endif

/* .data 944 B */
static u_int situation_message[236] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"\033F5%s\033F3 has begun battle with \033F4%s\033F3!!", (u_int)"\033F5%s\033F3 \"Another enemy?\"", (u_int)"\033F5%s\033F3 \"They've joined up, have they?\"", (u_int)"\033F5%s\033F3 \"They're strong! Be careful!\"",
    (u_int)"\033F5%s\033F3 \"Don't be drawn in! Wait for our allies!\"", (u_int)"\033F5%s\033F3 \"\033F4%s\033F3's force, worthy opponents!\"", (u_int)"\033F4%s\033F3 \"You thought you could pass me?\"", (u_int)"\033F5%s\033F3 \"All right! Rush them!\"",
    (u_int)"\033F5%s\033F3 \"Show them what we're made of!\"", (u_int)"\033F5%s\033F3 \"%s has fallen to my blade!\"", (u_int)"\033F5%s\033F3's troop has defeated \033F4%s\033F3's troop!", (u_int)"\033F4%s\033F3's troop is pulling back!",
    (u_int)"\033F4%s\033F3's force has been destroyed!", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3's force must not get ahead of us!\"", (u_int)"\033F6%s\033F3 has been cleared!", (u_int)"\033F5%s\033F3's troop has secured the gate!",
    (u_int)"\033F4%s\033F3's force's morale is dropping!", (u_int)"\033F5%s\033F3......%d defeated.", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3 is a true hero!\"", (u_int)"\033F5%s\033F3 \"I am a true hero!\"",
    (u_int)"\033F5%s\033F3 \"\033F5%s\033F3, an unbeatable warrior!\"", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3, just as I expected!\"", (u_int)"\033F5%s\033F3 \"Don't let \033F5%s\033F3 get ahead of you!\"", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3! Just as I expected!\"",
    (u_int)"\033F5%s\033F3 \"\033F5%s\033F3...just as I expected!\"", (u_int)"\033F5%s\033F3's force's morale is skyrocketing!", (u_int)"\033F5%s\033F3's force is in trouble!", (u_int)"HQ is in trouble! Need assistance immediately!",
    (u_int)"\033F5%s\033F3 \"Hang on! Friends are on the way!\"", (u_int)"\033F5%s\033F3 \"I've got to do something!\"", (u_int)"\033F5%s\033F3 \"We can't hold them!\"", (u_int)"\033F5%s\033F3 \"Is this the end?\"",
    (u_int)"\033F5%s\033F3 \"Where are the reinforcements?\"", (u_int)"\033F5%s\033F3 \"It\201fs time to get serious!\"", (u_int)"\033F4%s\033F3......%d defeated!", (u_int)"\033F5%s\033F3 \"Can no one stop \033F4%s\033F3?!\"",
    (u_int)"\033F5%s\033F3 \"\033F5%s\033F3, you coyote!\"", (u_int)"\033F3An enemy ambush has appeared!", (u_int)"\033F3Enemy reinforcements have appeared.", (u_int)"\033F5%s\033F3's force's morale is dropping!",
    (u_int)"\033F5%s\033F3 has died in battle!", (u_int)"\033F5%s\033F3 \"Lord \033F5%s\033F3, Be well...\"", (u_int)"\033F5%s\033F3 \"Forgive me...\"", (u_int)"\033F5%s\033F3 \"Please be careful!\"",
    (u_int)"\033F5%s\033F3 \"Lord \033F5%s\033F3, we're too deep...!\"", (u_int)"\033F5%s\033F3 \"Lord \033F5%s\033F3, let's find our allies!\"", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3! You're too far ahead! Draw back!\"", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3, Please! Draw Back!!!\"",
    (u_int)"\033F4%s\033F3's force's morale is increasing!", (u_int)"\033F4%s\033F3 \"I have taken the enemy commander \033F5%s\033F3!!\"", (u_int)"\033F5%s\033F3's troop has been scattered by \033F4%s\033F3's troop!!", (u_int)"\033F5%s\033F3's troop is retreating!!",
    (u_int)"\033F5%s\033F3's force has been obliterated.", (u_int)"\033F4%s\033F3's troop has secured the gate!!", (u_int)"\033F5Zhang Fei\033F3 \"Brother...Forgive me...\"", (u_int)"\033F5Guan Yu\033F3 \"\033F5Zhang Fei\033F3...I leave our Brother in your hands...\"",
    (u_int)"\033F5Guan Yu\033F3 \"Brother...I'm sorry...\"", (u_int)"\033F5Xiahou Yuan\033F3 \"\033F5Dun\033F3...I leave the rest to you...\"", (u_int)"\033F5Xiahou Dun\033F3 \"\033F5Cao\033F3...Forgive me...\"", (u_int)"\033F5He Jin\033F3 \"Attack! Everyone attack!!\"",
    (u_int)"\033F5%s\033F3 \"Defeat the defending officer and open the gate!\"", (u_int)"\033F5Zhang Jiao\033F3 \"Go! Go! Go, my Yellow Turbans!\"", (u_int)"\033F5Zhang Jiao\033F3 \"Aargh!! We must take the enemy Commander!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F5Sun Jian\033F3, \033F5Liu Bei\033F3! Take your men and meet at \033F6Fan Shui Gate\033F3!\"",
    (u_int)"\033F5Yuan Shao\033F3 \"\033F5Cao Cao\033F3! Take your men around and attack the rear of \033F6Fan Shui Gate\033F3!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F5Cao Cao\033F3! Wait there until \033F6Fan Shui Gate\033F3 falls!\"", (u_int)"\033F4Dong Zhuo\033F3 \"\033F5%s\033F3! Let you win a little and you think you're invincible...\"", (u_int)"\033F4Dong Zhuo\033F3 \"\033F4Lu Bu\033F3! Bring me that fool's head!!\"",
    (u_int)"Bowmen have been reported at \033F6Fan Shui Gate\033F3!!", (u_int)"\033F4%s\033F3 \"What!?! \033F6Fan Shui Gate\033F3 has fallen...\"", (u_int)"\033F4Dong Zhuo\033F3 \"A Commander should be more careful...\"", (u_int)"\033F4Dong Zhuo\033F3 \"Now! As we planned!!!\"",
    (u_int)"An \033F4enemy ambush\033F3 has appeared to the rear of our troops!!", (u_int)"\033F5Cao Cao\033F3 \"All right! Let's get moving again! We must rendezvous with the main army!!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F4Lu Bu\033F3 is much better than you think!!!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F5%s\033F3! Don't get killed trying to beat him!!\"",
    (u_int)"\033F5Dong Zhuo\033F3 \"All armies on the front line!! Attack!!\"", (u_int)"\033F5Dong Zhuo\033F3 \"You useless pack of gutter snipes!!\"", (u_int)"\033F5Dong Zhuo\033F3 \"\033F5Lu Bu\033F3! It's up to you! Prove our army is better!!\"", (u_int)"\033F5Lu Bu\033F3 and his men are moving for the front lines!!",
    (u_int)"\033F5Dong Zhuo\033F3 \"\033F5Diao Chan\033F3! Go to the front lines! Cheer up our men!!\"", (u_int)"\033F5Lu Bu\033F3 \"What!?! \033F5Diao Chan\033F3 is dead? It can't be!!\"", (u_int)"\033F5Lu Bu\033F3 \"Why was \033F5Diao Chan\033F3 sent to the front?!\"", (u_int)"\033F4Lu Bu\033F3 \"\033F5Dong Zhuo\033F3! You can apologize to \033F5Diao Chan\033F3 personally...in hell!!\"",
    (u_int)"\033F4Lu Bu\033F3 has changed sides! \033F4Lu Bu\033F3 has changed sides!!!", (u_int)"\033F5Cao Cao\033F3 \"\033F5Zhang Liao\033F3, \033F5Xu Zhu\033F3, \033F5Guan Yu\033F3! Save \033F6Baima Castle\033F3!!!\"", (u_int)"\033F5Cao Cao\033F3 \"\033F5Xiahou Dun\033F3! Defend \033F6Central Stronghold\033F3!!\"", (u_int)"\033F5Cao Cao\033F3 \"\033F5Dian Wei\033F3! Don't let the enemy near the castle gate!!\"",
    (u_int)"\033F4Wen Chou\033F3has started for \033F6Baima Castle\033F3!!", (u_int)"\033F4Yuan Shao\033F3's main force has headed for \033F6Guan Du Castle\033F3!!!", (u_int)"\033F5Cao Cao\033F3 \"The force on the northern line will attack the supply depot at \033F6Wu Chao\033F3!!\"", (u_int)"\033F4Liu Bei\033F3 \"Why is \033F5Guan Yu\033F3 with \033F5Cao Cao\033F3's army??\"",
    (u_int)"\033F4Liu Bei\033F3 \"\033F4Fei\033F3! We have to pull back!!\"", (u_int)"\033F5Cao Cao\033F3 \"The enemy has lost their supplies! They're panicking!!\"", (u_int)"\033F5Cao Cao\033F3 \"All armies! Attack the \033F6enemy's main camp\033F3!!\"", (u_int)"Catapults have been reported in front of the \033F6Guan Du Castle Gate\033F3!!",
    (u_int)"Bowmen have been reported in front of the \033F6Guan Du Castle Gate\033F3!!", (u_int)"\033F4%s\033F3's force is retreating!!", (u_int)"\033F5Yuan Shao\033F3 \"We don't need a lot of strategies!!\"", (u_int)"\033F5Yuan Shao\033F3 \"We shall hit them from the front!!\"",
    (u_int)"\033F5Yuan Shao\033F3 \"\033F5Yan Liang\033F3, you fool...You let your guard down!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F5Wen Chou\033F3! Take your men and help \033F5Yan Liang\033F3!!\"", (u_int)"\033F5Yuan Shao\033F3 \"\033F5Wen Chou\033F3! Take \033F5Yan Liang\033F3's place! Take \033F6Baima Castle\033F3!!\"", (u_int)"\033F4Guan Yu\033F3 \"What!?! \033F5Brother\033F3 is with \033F5Yuan Shao\033F3...\"",
    (u_int)"\033F4Guan Yu\033F3 \"...My men and I shall retreat!!\"", (u_int)"\033F5Yuan Shao\033F3 \"It is about time to order the attack...\"", (u_int)"\033F5Yuan Shao\033F3 \"Main Force! Move to the front of \033F6Guan Du Castle\033F3!\"", (u_int)"Enemies have attacked the supply depot at \033F6Wu Chao\033F3!!!",
    (u_int)"\033F5Chun Yuqiong\033F3's force has been scattered!!", (u_int)"\033F4Cao Cao\033F3 \"The enemy has lost their supplies. They're wavering!!\"", (u_int)"\033F4Cao Cao\033F3 \"All Armies! Attack the \033F6enemy's main camp\033F3!!\"", (u_int)"\033F4Zhang He\033F3 and \033F4Gao Lan\033F3 have defected!!",
    (u_int)"\033F5Liu Bei\033F3 \"My main force will secure the landing point at \033F6Han Shui\033F3!!\"", (u_int)"\033F5Liu Bei\033F3 \"All units! Stop the enemy!!\"", (u_int)"\033F5Zhao Yun\033F3 \"They shall take this position over my dead body!!\"", (u_int)"\033F5Guan Yu\033F3 \"Men! We must hold them here!!\"",
    (u_int)"\033F5Zhang Fei\033F3 \"Whatever happens, don't let them pass!!\"", (u_int)"The enemy's main force has arrived!!", (u_int)"\033F5Liu Bei\033F3 \"Their main force...All units, converge on my location!!\"", (u_int)"\033F5Liu Bei\033F3 \"We must hold this point until reinforcements arrive!!\"",
    (u_int)"\033F5Liu Bei\033F3 \"Finally, reinforcements...\"", (u_int)"\033F5Liu Bei\033F3 \"Now we're ready. It's time to attack!!\"", (u_int)"\033F5%s\033F3 \"\033F4Liu Bei\033F3! You shall not escape!\"", (u_int)"\033F4Zhao Yun\033F3 \"They shall take this position over my dead body!!\"",
    (u_int)"\033F4Guan Yu\033F3 \"Men! We must hold them here!!\"", (u_int)"\033F4Zhang Fei\033F3 \"Whatever happens, don't let them pass!!\"", (u_int)"\033F5%s\033F3 \"\033F4Guan Yu\033F3, \033F4Zhang Fei\033F3, \033F4Zhao Yun\033F3...truly formidable opponents...\"", (u_int)"\033F5Cao Cao\033F3 \"\033F5%s\033F3! Bring me back their heads!!\"",
    (u_int)"Reinforcements have arrived!", (u_int)"\033F5Cao Cao\033F3 \"All units! Attack! Break through the enemy guard!!\"", (u_int)"\033F4Liu Bei\033F3 \"We have no choice but to pull back...\"", (u_int)"\033F4Liu Bei\033F3's troop has retreated from the battlefield!!",
    (u_int)"\033F5Cao Cao\033F3 \"The coward...he got away...\"", (u_int)"\033F5%s\033F3 \"All units! Attack! Don't let them come aground!!\"", (u_int)"\033F5%s\033F3 \"When a southeastern wind blows, \033F5Huang Gai\033F3 is to burn the ships!!\"", (u_int)"\033F5%s\033F3 \"We must hold until then!!\"",
    (u_int)"\033F5%s\033F3 \"\033F5Zhuge Liang\033F3...when will the wind come!!\"", (u_int)"\033F5%s\033F3 \"Yehh!! It's begun to blow!!\"", (u_int)"\033F4Cao Cao\033F3 \"\033F4Xu Huang\033F3, \033F4Zhang He\033F3! Take your men in behind \033F4Cao Ren\033F3!!\"", (u_int)"\033F5%s\033F3 \"What! They anticipated our plan?!!\"",
    (u_int)"\033F5%s\033F3 \"\033F5Lu Xun\033F3! Begin the attack! Take the \033F6opposing eastern bank\033F3!!\"", (u_int)"\033F5%s\033F3 \"\033F5Lu Xun\033F3! Take the \033F6opposing eastern bank\033F3!!\"", (u_int)"\033F5%s\033F3 \"\033F5Huang Gai\033F3! In the confusion, you get ready to set the fires!!!!\"", (u_int)"\033F5%s\033F3 \"You're taking too long...\033F5Zhuge Liang\033F3...\"",
    (u_int)"\033F5Huang Gai\033F3 \"Preparations have been completed. Setting the fire!!\"", (u_int)"\033F4Cao Cao\033F3 \"My navy...\033F5Zhou Yu\033F3! You bastard!!\"", (u_int)"\033F5%s\033F3 \"All units! Press the attack! Don't let \033F4Cao Cao\033F3 leave here alive!!\"", (u_int)"\033F4Cao Pi\033F3 \"Father! Leave this to me! You must escape!!\"",
    (u_int)"\033F4Cao Cao\033F3 \"There's no other choice! Take care, my son!!\"", (u_int)"\033F4Cao Cao\033F3's troop has begun to retreat!!", (u_int)"\033F5%s\033F3 \"Listen up! \033F4Cao Cao\033F3 must not escape!!!\"", (u_int)"\033F4Cao Cao\033F3's troop has fled the field!!",
    (u_int)"\033F5%s\033F3 \"He got away...\"", (u_int)"\033F5Cao Cao\033F3 \"All units! Attack! Make them fear the name of Cao!!\"", (u_int)"The \033F4enemy's ambush force\033F3 has arrived!!", (u_int)"\033F5Cao Cao\033F3 \"\033F5Xu Huang\033F3, \033F5Zhang He\033F3! Take your men and reinforce the left wing!!!\"",
    (u_int)"\033F4%s\033F3 \"It can't be! How have they anticipated our plan!!!\"", (u_int)"The boats in the left wing have gone up in flames!", (u_int)"\033F5Cao Cao\033F3 \"Damn! This must have been their target the entire time!!\"", (u_int)"\033F5Cao Cao\033F3 \"My navy!...\033F4Zhou Yu\033F3, you bastard!!\"",
    (u_int)"\033F5Reinforcements\033F3 have arrived from the rear!!", (u_int)"\033F5Cao Cao\033F3 \"Now, our forces are equal! Victory or death!!\"", (u_int)"\033F5%s\033F3 \"All units! Attack!!\"", (u_int)"\033F5%s\033F3 \"The enemy force has been forced to the left and right wings.!!\"",
    (u_int)"\033F5%s\033F3 \"\033F5Zhou Yu\033F3! Attack the enemy center! The line is thin there!!\"", (u_int)"\033F5%s\033F3 \"\033F5Huang Gai\033F3! Swing around and attack from the side!!\"", (u_int)"\033F5%s\033F3 \"\033F5Lu Xun\033F3, \033F5Lu Meng\033F3, \033F5Taishi Ci\033F3!! Concentrate on defense!!\"", (u_int)"\033F5%s\033F3 \"\033F5Han Dang\033F3! Take your troops and support \033F5Taishi Ci\033F3!!\"",
    (u_int)"\033F5%s\033F3 \"\033F5Cheng Pu\033F3! Back up \033F5%s\033F3!!\"", (u_int)"\033F4Cao Cao\033F3 \"The lines at the enemy's main camp have thinned. Go! \033F4Zhang Liao\033F3!!\"", (u_int)"An \033F4enemy attack force\033F3 has appeared to the east of the main camp!!", (u_int)"\033F5%s\033F3 \"\033F5%s\033F3! Protect our Lord!!\"",
    (u_int)"\033F5%s\033F3 \"\033F5Lord %s\033F3! Protect out Lord!!\"", (u_int)"\033F4Cao Cao\033F3 \"Hmph! Reinforcements...\"", (u_int)"\033F4Cao Cao\033F3 All units! Together now! Charge them!\"", (u_int)"\033F5%s\033F3 \"3F4Cao Cao\033F3...a little too eager...\033F5Gan Ning\033F3! Now!!\"",
    (u_int)"\033F5%s\033F3 \"If Wei has \033F4Zhang Liao\033F3, then Wu has \033F5Gan Ning\033F3!!\"", (u_int)"The gate at \033F6Ru Xu Kou\033F3 has fallen!!!", (u_int)"\033F5Cao Cao\033F3 \"\033F5Xiahou Dun\033F3! \033F5Cao Ren\033F3! Blast a path through the enemy wings!!\"", (u_int)"\033F5Cao Cao\033F3 \"\033F5Dian Wei\033F3! Protect the middle!!\"",
    (u_int)"\033F4Han Dang\033F3's force is moving to the left wing!!", (u_int)"\033F4Cheng Pu\033F3's force is moving to the right wing!!", (u_int)"\033F5Cao Cao\033F3 \"The lines at the enemy's main camp have thinned. Go! \033F5Zhang Liao\033F3!!\"", (u_int)"\033F5Cao Cao\033F3 \"Hmph! Reinforcements...\"",
    (u_int)"\033F5Cao Cao\033F3 \"All units! Together now! Charge them!\"", (u_int)"\033F4%s\033F3 \"3F4Cao Cao\033F3...a little too eager...\033F5Gan Ning\033F3! Now!!\"", (u_int)"The enemy has appeared to the south of \033F6He Fei Castle\033F3!!!", (u_int)"\033F4%s\033F3 \"If Wei has \033F5Zhang Liao\033F3, then Wu has \033F4Gan Ning\033F3!!\"",
    (u_int)"\033F6He Fei Castle\033F3 has fallen!!", (u_int)"\033F5%s\033F3 \"\033F5Zhou Yu\033F3, \033F5Lu Meng\033F3! Surround \033F4Guan Yu\033F3!!\"", (u_int)"\033F5%s\033F3 \"\033F5Taishi Ci\033F3, \033F5Gan Ning\033F3! Protect the \033F6central area\033F3!!\"", (u_int)"\033F5%s\033F3 \"\033F5Lu Xun\033F3! Prepare for \033F4Zhang Fei\033F3's attack!!\"",
    (u_int)"\033F4Zhang Fei\033F3 \"You killed my Brother!! Cowards of Wu! Prepare to pay!!!\"", (u_int)"\033F4Guan Yu\033F3 \"You killed my son!! Cowards of Wu! Prepare to pay!!!\"", (u_int)"\033F4Guan Yu\033F3 \"You killed \033F4Zhang Fei\033F3! Cowards of Wu! Prepare to pay!!!\"", (u_int)"\033F4Enemy reinforcements\033F3 have appeared behind \033F5Lu Meng\033F3!!",
    (u_int)"\033F5Lu Xun\033F3 \"I have a plan! We shall attack \033F4Zhang Fei\033F3 from the rear!!\"", (u_int)"\033F5Lu Xun\033F3's troop has arrived to the rear of \033F4Zhang Fei\033F3's force!!", (u_int)"\033F4Zhang Fei\033F3's force has taken serious damage!!", (u_int)"\033F5Lu Xun\033F3 \"Destroy \033F4Zhang Fei\033F3's force in the confusion!!\"",
    (u_int)"Enemy reinforcements have arrived!!", (u_int)"\033F5Guan Yu\033F3's force has been caught between \033F4Zhou Yu\033F3 and \033F4Lu Meng\033F3's force! He is in trouble!!", (u_int)"\033F5Liu Bei\033F3 \"\033F5Zhao Yun\033F3! Attack \033F4Lu Meng\033F3 from the rear and save \033F5Guan Yu\033F3!!\"", (u_int)"\033F5Liu Bei\033F3 \"\033F5Huang Zhong\033F3, \033F5Ma Chao\033F3! Take the \033F6central area\033F3!!\"",
    (u_int)"\033F5Liu Bei\033F3 \"\033F5Zhang Fei\033F3! Break through \033F4Lu Xun\033F3's lines and head for the enemy's main camp!!\"", (u_int)"\033F5Zhang Fei\033F3 \"You killed my Brother!! Cowards of Wu! Prepare to pay!!!\"", (u_int)"\033F5Guan Yu\033F3 \"You killed \033F5Zhang Fei\033F3!! Cowards of Wu! Prepare to pay!!!\"", (u_int)"An enemy troops have landed to the east of the main camp!!",
    (u_int)"\033F5Zhang Fei\033F3 \"Hmph!! \033F5Yan Yan\033F3! Protect the main camp!!\"", (u_int)"\033F4Lu Xun\033F4 \"\033F5Zhang Fei\033F3...his guard is slipping...\"", (u_int)"\033F4Lu Xun\033F4 \"Set an \033F4ambush\033F3 to the rear of \033F5Zhang Fei\033F3!!\"", (u_int)"A fire has started to the rear of \033F5Zhang Fei\033F3's force!!",
    (u_int)"\033F5Zhang Fei\033F3's force has taken heavy damage!!", (u_int)"\033F4Lu Xun\033F3 \"Use the confusion! Scatter \033F5Zhang Fei\033F3 and his men!!\"", (u_int)"\033F5Zhang Fei\033F3 \"\033F4Lu Xun\033F3, you bastard!!\"", (u_int)"\033F5Zhuge Liang\033F3 \"So you think you can overcome my stone warrior formation, do you?\"",
    (u_int)"Reinforcements have arrived!!", (u_int)"\033F5Zhuge Liang\033F3 \"First, we shall remove the enemy placements on \033F6the southern bank of Wei Shui\033F3!!\"", (u_int)"\033F5Zhuge Liang\033F3 \"\033F5Zhao Yun\033F3, \033F5Ma Chao\033F3, \033F5Huang Zhong\033F3! Begin the attack!!\"", (u_int)"\033F5Zhuge Liang\033F3 \"\033F5Guan Yu\033F3, \033F5Zhang Fei\033F3! Do not let the enemy across the river!!\"",
    (u_int)"\033F5Zhang Fei\033F3 \"They aren't moving at all...\"", (u_int)"\033F5Zhang Fei\033F3 \"Listen, men! We'll attack them instead!!\"", (u_int)"\033F5Zhuge Liang\033F3 \"\033F5Zhang Fei\033F3! That's what they want!!\"", (u_int)"\033F4Enemy troops\033F3 have appeared behind \033F5Zhang Fei\033F3!!",
    (u_int)"\033F5Zhang Fei\033F3 \"You dogs, what a cowardly thing to do!!\"", (u_int)"\033F5Liu Bei\033F3 \"\033F5%s\033F3! Do whatever you must but save \033F5Zhang Fei\033F3!!\"", (u_int)"\033F5Zhuge Liang\033F3 \"\033F5Guan Yu\033F3! Move to the attack! Cut down the enemy's right wing!\"", (u_int)"\033F5Zhuge Liang\033F3 \"\033F5Jiang Wei\033F3! \033F5Wei Yan\033F3! Begin the attack!!\"",
    (u_int)"\033F5Cao Cao\033F3 \"Attack the left and right wings! Close the enemy's gate!!\"", (u_int)"\033F5Cao Cao\033F3 \"Those in the center! Defend the bridge! Don't let the enemy pass!!\"", (u_int)"The attacks on the left and right wings are going as planned!!", (u_int)"\033F5Cao Cao\033F3 \"The enemy line's are too thin...\"",
    (u_int)"\033F4Zhuge Liang\033F3 \"\033F4Jiang Wei\033F3! \033F4Wei Yan\033F3! Begin the attack!!\"", (u_int)"Enemy troops have appeared to the rear of the left and right wings!!", (u_int)"\033F5Cao Cao\033F3 \"A trap!!\"", (u_int)"Enemy crossbow troops have been sighted!!"
#else
    (u_int)"\033F5%s\033F3\214R\201A\033F4%s\033F3\214R\202\306\220\355\223\254\212J\216n\201I\201I", (u_int)"\033F5%s\033F3\201u\220V\216\350\202\252\227\210\202\275\202\251\201c\201v", (u_int)"\033F5%s\033F3\201u\215\207\227\254\202\263\202\352\202\275\202\251\201c\201v", (u_int)"\033F5%s\033F3\201u\216\350\213\255\202\242\202\274\201I\201@\220S\202\265\202\304\214\234\202\251\202\352\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\227F\214R\202\252\223\236\222\205\202\267\202\351\202\334\202\305\220[\222\307\202\242\202\267\202\351\202\310\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\263\202\267\202\252\202\315\033F4%s\033F3\214R\201I\201@\216\350\213\255\202\242\202\310\201c\201v", (u_int)"\033F4%s\033F3\201u\211\344\202\252\214R\202\360\224\262\202\257\202\351\202\306\202\305\202\340\202\250\202\340\202\301\202\275\202\251\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\210\352\213C\202\311\211\237\202\265\202\302\202\324\202\267\202\274\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\211\344\202\252\214R\202\314\213\255\202\263\201A\214\251\202\271\202\302\202\257\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\223G\217\253\033F4%s\033F3\223\242\202\277\216\346\202\301\202\275\202\350\201I\201I\201v", (u_int)"\033F5%s\033F3\221\340\201A\033F4%s\033F3\221\340\202\360\214\202\224j\201I\201I", (u_int)"\033F4%s\033F3\221\340\221\336\213p\201I\201I",
    (u_int)"\033F4%s\033F3\214R\217\301\226\305\201I\201I", (u_int)"\033F5%s\033F3\201u\211\344\202\347\202\340\033F5%s\033F3\214R\202\311\214\343\202\352\202\360\216\346\202\351\202\310\201I\201I\201v", (u_int)"\033F6%s\033F3\223\313\224j\201I\201I", (u_int)"\033F5%s\033F3\221\340\201A\223G\220i\223\374\213\222\223_\202\360\225\225\215\275\201I\201I",
    (u_int)"\033F4%s\033F3\214R\216m\213C\222\341\211\272\201I\201I", (u_int)"\033F5%s\033F3\201A%d\220l\214\202\224j\201I\201I", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\202\261\202\273\220^\202\314\216O\232\240\226\263\221o\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\211\344\202\261\202\273\202\315\220^\202\314\216O\232\240\226\263\221o\202\310\202\350\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\202\261\202\273\226\234\225v\225s\223\226\202\314\215\213\214\206\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\263\202\267\202\252\202\315\033F5%s\033F3\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\221\274\202\314\216\322\202\340\033F5%s\033F3\202\311\214\343\202\352\202\360\202\306\202\351\202\310\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\263\202\267\202\252\202\276\202\310\033F5%s\033F3\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\202\263\202\267\202\252\202\315\033F5%s\033F3\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\214R\216m\213C\217\343\217\270\201I\201I", (u_int)"\033F5%s\033F3\214R\213\352\220\355\201I\201I", (u_int)"\226{\220w\213\352\220\355\216\212\213}\227\210\211\207\202\271\202\346\201I\201I",
    (u_int)"\033F5%s\033F3\201u\211\207\214R\202\252\223\236\222\205\202\267\202\351\202\334\202\305\221\317\202\246\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\261\202\314\202\334\202\334\202\305\202\315\202\242\202\251\202\361\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\227}\202\246\202\253\202\352\202\312\202\251\201c\201v", (u_int)"\033F5%s\033F3\201u\202\261\202\352\202\334\202\305\202\251\201c\201v",
    (u_int)"\033F5%s\033F3\201u\211\207\214R\202\315\227\210\202\312\202\314\202\251\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\212o\214\345\202\360\214\210\202\337\202\351\202\251\201c\201v", (u_int)"\033F4%s\033F3\201A%d\220l\214\202\224j\201I\201I", (u_int)"\033F5%s\033F3\201u\033F4%s\033F3\202\360\216~\202\337\202\347\202\352\202\351\216\322\202\315\202\250\202\347\202\361\202\314\202\251\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\202\250\202\314\202\352\033F4%s\033F3\201I\201I\201v", (u_int)"\033F3\223G\212\357\217P\225\224\221\340\217o\214\273\201I\201I", (u_int)"\033F3\223G\211\207\214R\225\224\221\340\217o\214\273\201I\201I", (u_int)"\033F5%s\033F3\214R\216m\213C\222\341\211\272\201I\201I",
    (u_int)"\033F5%s\033F3\220\355\216\200\201I\201I", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\227l\201A\202\262\225\220\211^\202\360\201c\201v", (u_int)"\033F5%s\033F3\201u\220\\\202\265\226\363\202\262\202\264\202\242\202\334\202\271\202\312\201c\201v", (u_int)"\033F5%s\033F3\201u\202\307\202\244\202\251\202\262\226\263\216\226\202\305\201c\201v",
    (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\227l\201A\223\313\217o\202\265\202\267\202\254\202\251\202\306\221\266\202\266\202\334\202\267\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\227l\201A\227F\214R\202\306\215\207\227\254\202\242\202\275\202\265\202\334\202\265\202\345\202\244\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\201A\217o\211\337\202\254\202\276\202\274\201I\201@\216\251\217d\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\201A\202\262\216\251\217d\202\255\202\276\202\263\202\352\201I\201v",
    (u_int)"\033F4%s\033F3\214R\216m\213C\217\343\217\270\201I\201I", (u_int)"\033F4%s\033F3\201u\221\215\221\345\217\253\033F5%s\033F3\223\242\202\277\216\346\202\301\202\275\202\350\201I\201I\201v", (u_int)"\033F5%s\033F3\221\340\201A\033F4%s\033F3\221\340\202\311\202\346\202\350\224s\221\226\201I\201I", (u_int)"\033F5%s\033F3\221\340\221\336\213p\201I\201I",
    (u_int)"\033F5%s\033F3\214R\217\301\226\305\201I\201I", (u_int)"\033F4%s\033F3\221\340\202\311\202\346\202\350\220i\223\374\213\222\223_\212\327\227\216\201I\201I", (u_int)"\033F5\222\243\224\362\033F3\201u\214Z\216\322\201c\202\267\202\334\202\313\202\245\201c\201v", (u_int)"\033F5\212\326\211H\033F3\201u\033F5\227\203\223\277\033F3\201c\214Z\216\322\202\360\227\212\202\336\201c\201v",
    (u_int)"\033F5\212\326\211H\033F3\201u\214Z\216\322\201c\220\\\202\265\226\363\202\262\202\264\202\347\202\312\201c\201v", (u_int)"\033F5\211\304\214\362\225\243\033F3\201u\033F5\223\325\214Z\033F3\201c\214\343\202\315\227\212\202\336\201c\201v", (u_int)"\033F5\211\304\214\362\223\325\033F3\201u\033F5\226\320\223\277\033F3\201c\202\267\202\334\202\312\201c\201v", (u_int)"\033F5\211\275\220i\033F3\201u\221S\214R\223\313\214\202\202\271\202\346\202\301\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\216\347\217\253\202\360\223|\202\265\202\304\217\351\226\345\202\360\223\313\224j\202\271\202\346\201I\201I\201v", (u_int)"\033F5\222\243\212p\033F3\201u\215s\202\257\202\242\201I\201@\211\251\213\320\202\314\216q\202\347\202\346\201I\201I\201v", (u_int)"\033F5\222\243\212p\033F3\201u\202\250\202\314\202\352\201c\221_\202\244\202\315\223G\221\215\221\345\217\253\202\275\202\276\210\352\220l\202\266\202\341\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\221\267\214\230\033F3\201E\033F5\227\253\224\365\033F3\227\274\214R\202\315\033F6\372\366\220\205\212\326\033F3\221O\202\311\217W\214\213\202\271\202\346\201I\201I\201v",
    (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\221\202\221\200\033F3\214R\202\315\211I\211\361\202\265\202\304\033F6\372\366\220\205\212\326\033F3\227\240\202\360\226\332\216w\202\271\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\221\202\221\200\033F3\214R\202\315\033F6\372\366\220\205\212\326\033F3\212\327\227\216\202\334\202\305\221\322\213@\202\271\202\346\201I\201I\201v", (u_int)"\033F4\223\237\221\354\033F3\201u\202\250\202\314\202\352\033F5%s\033F3\201I\201@\222\262\216q\202\311\202\314\202\350\202\250\202\301\202\304\201c\201v", (u_int)"\033F4\223\237\221\354\033F3\201u\033F4\230C\225z\033F3\201I\201@\223z\202\314\216\361\202\360\216\235\202\301\202\304\202\334\202\242\202\352\201I\201I\201v",
    (u_int)"\033F6\372\366\220\205\212\326\033F3\202\311\213|\225\272\221\275\220\224\212m\224F\201I\201I", (u_int)"\033F4%s\033F3\201u\033F6\372\366\220\205\212\326\033F3\202\252\227\216\202\277\202\275\202\276\202\306\201c\201v", (u_int)"\033F4\223\237\221\354\033F3\201u\221\215\221\345\217\253\202\252\202\314\202\261\202\314\202\261\202\306\221O\202\311\217o\202\304\202\253\202\250\202\301\202\304\201c\201v", (u_int)"\033F4\223\237\221\354\033F3\201u\227\341\202\314\215\364\202\360\216\300\215s\202\271\202\346\201I\201I\201v",
    (u_int)"\211\344\202\252\214R\214\343\225\373\202\311\033F4\223G\225\232\225\272\225\224\221\340\033F3\217o\214\273\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\220i\214R\215\304\212J\201I\201@\226{\221\340\202\306\215\207\227\254\202\267\202\351\202\274\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F4\230C\225z\033F3\202\314\215\204\227E\202\315\202\250\202\334\202\246\202\314\221z\221\234\202\360\217\343\211\361\202\351\202\274\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F4%s\033F3\201I\201@\226\263\227\235\202\311\223\242\202\277\216\346\202\353\202\244\202\306\202\315\216v\202\244\202\310\201I\201I\201v",
    (u_int)"\033F5\223\237\221\354\033F3\201u\221O\211q\202\314\212e\214R\222c\201A\215U\214\202\202\360\212J\216n\202\271\202\242\201I\201I\201v", (u_int)"\033F5\223\237\221\354\033F3\201u\202\307\202\242\202\302\202\340\202\261\202\242\202\302\202\340\226\360\202\311\227\247\202\275\202\312\202\355\201I\201I\201v", (u_int)"\033F5\223\237\221\354\033F3\201u\033F5\230C\225z\033F3\201I\201@\202\250\202\334\202\246\202\314\225\220\227E\202\305\211\344\202\252\214R\210\320\202\360\216\246\202\271\201I\201I\201v", (u_int)"\033F5\230C\225z\033F3\214R\201I\201@\221O\220\374\202\311\214\374\202\257\220i\214R\212J\216n\201I\201I",
    (u_int)"\033F5\223\237\221\354\033F3\201u\033F5\346\270\220\344\033F3\201I\201@\221O\220\374\202\326\214\374\202\251\202\242\225\272\202\314\216m\213C\202\360\214\333\225\221\202\271\202\346\201I\201I\201v", (u_int)"\033F5\230C\225z\033F3\201u\033F5\346\270\220\344\033F3\202\252\216\200\202\361\202\276\202\276\202\306\201c\224n\216\255\202\310\201I\201I\201v", (u_int)"\033F5\230C\225z\033F3\201u\211\275\202\344\202\246\033F5\346\270\220\344\033F3\202\360\221O\220\374\202\311\217o\202\265\202\275\202\314\202\276\201I\201I\201v", (u_int)"\033F4\230C\225z\033F3\201u\202\250\202\314\202\352\033F5\223\237\221\354\033F3\201I\201@\226\273\223y\202\305\033F5\346\270\220\344\033F3\202\311\230l\202\321\202\351\202\252\202\346\202\242\201I\201I\201v",
    (u_int)"\033F4\230C\225z\033F3\214R\224\275\213t\201I\201@\033F4\230C\225z\033F3\214R\224\275\213t\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\222\243\227\311\033F3\201A\033F5\213\226\222\226\033F3\201A\033F5\212\326\211H\033F3\214R\202\315\033F6\224\222\224n\217\351\033F3\202\360\213~\202\246\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\211\304\214\362\223\325\033F3\214R\202\315\033F6\222\206\211\233\215\324\033F3\202\360\216\200\216\347\202\271\202\346\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\223T\350\350\033F3\214R\202\315\217\351\226\345\202\311\223G\225\272\202\360\213\337\202\303\202\257\202\351\202\310\201I\201I\201v",
    (u_int)"\033F4\225\266\217X\033F3\214R\033F6\224\222\224n\217\351\033F3\202\326\214\374\202\257\220i\214R\212J\216n\201I\201I", (u_int)"\033F4\345\315\217\320\033F3\214R\226{\221\340\033F6\212\257\223n\217\351\033F3\202\326\214\374\202\257\220i\214R\212J\216n\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\226k\225\224\220\355\220\374\202\314\214R\202\315\033F6\211G\221\203\033F3\202\314\225\272\227\306\214\311\202\360\217P\214\202\202\271\202\346\201I\201I\201v", (u_int)"\033F4\227\253\224\365\033F3\201u\202\310\202\272\033F5\221\202\221\200\033F3\214R\202\311\033F5\212\326\211H\033F3\202\252\201c\201v",
    (u_int)"\033F4\227\253\224\365\033F3\201u\033F4\227\203\223\277\033F3\201I\201@\202\261\202\261\202\315\221\336\202\255\202\274\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\223G\202\315\225\272\227\306\202\360\216\270\202\242\225\202\202\253\221\253\202\276\202\301\202\304\202\250\202\351\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\221S\214R\033F6\223G\226{\220w\033F3\202\311\223\313\223\374\202\271\202\346\201I\201I\201v", (u_int)"\033F6\212\257\223n\217\351\226\345\221O\033F3\202\311\223G\224\255\220\316\216\324\225\224\221\340\212m\224F\201I\201I",
    (u_int)"\033F6\212\257\223n\217\351\226\345\221O\033F3\202\311\223G\213|\225\224\221\340\221\275\220\224\212m\224F\201I\201I", (u_int)"\033F4%s\033F3\214R\221\336\213p\201I\201I", (u_int)"\033F5\345\315\217\320\033F3\201u\213\346\201X\202\275\202\351\220\355\217p\202\310\202\307\226\263\227p\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\220\263\226\312\202\251\202\347\223\260\201X\202\306\215U\202\337\227\247\202\304\202\242\201I\201I\201v",
    (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\212\347\227\307\033F3\202\337\201c\226\373\222f\202\265\202\250\202\301\202\304\201c\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\225\266\217X\033F3\214R\201I\201@\033F5\212\347\227\307\033F3\214R\202\311\211\301\220\250\202\271\202\346\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\033F5\225\266\217X\033F3\214R\201I\201@\033F5\212\347\227\307\033F3\214R\202\311\221\326\202\355\202\350\033F6\224\222\224n\217\351\033F3\202\360\215U\202\337\202\346\201I\201I\201v", (u_int)"\033F4\212\326\211H\033F3\201u\033F5\214Z\216\322\033F3\202\252\033F5\345\315\217\320\033F3\214R\202\311\202\242\202\351\202\276\202\306\201c\201v",
    (u_int)"\033F4\212\326\211H\033F3\201u\201c\211\344\202\252\214R\202\315\221\336\213p\202\242\202\275\202\267\201I\201I\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\202\273\202\353\202\273\202\353\221\215\215U\214\202\202\311\210\332\202\351\202\251\201c\201v", (u_int)"\033F5\345\315\217\320\033F3\201u\226{\221\340\201A\033F6\212\257\223n\217\351\033F3\221O\202\334\202\305\221O\220i\201I\201I\201v", (u_int)"\033F6\211G\221\203\033F3\225\272\227\306\214\311\202\311\223G\217P\201I\201I",
    (u_int)"\033F5\217~\230\260\340\371\033F3\214R\211\363\226\305\201I\201I", (u_int)"\033F4\221\202\221\200\033F3\201u\223G\202\315\225\272\227\306\202\360\216\270\202\242\225\202\202\253\221\253\202\276\202\301\202\304\202\250\202\351\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\221S\214R\033F6\223G\226{\220w\033F3\202\311\223\313\223\374\202\271\202\346\201I\201I\201v", (u_int)"\033F4\222\243\215P\033F3\214R\222c\224\276\213t\201I\201I",
    (u_int)"\033F5\227\253\224\365\033F3\201u\211\344\202\252\226{\221\340\202\315\033F6\212\277\220\205\033F3\202\314\211\207\214R\217\343\227\244\222n\223_\202\360\212m\225\333\202\267\202\351\201I\201I\201v", (u_int)"\033F5\227\253\224\365\033F3\201u\212e\214R\202\315\223G\202\314\220i\214R\202\360\202\255\202\242\216~\202\337\202\346\201I\201I\201v", (u_int)"\033F5\346\342\211_\033F3\201u\211\344\202\252\226\275\202\311\202\251\202\246\202\304\202\340\202\261\202\261\202\315\216\347\202\350\222\312\202\267\201I\201I\201v", (u_int)"\033F5\212\326\211H\033F3\201u\212F\202\314\216\322\201I\201@\202\310\202\361\202\306\202\265\202\304\202\340\202\261\202\261\202\360\216\347\202\350\222\312\202\267\202\314\202\276\201I\201I\201v",
    (u_int)"\033F5\222\243\224\362\033F3\201u\226\354\230Y\202\307\202\340\201I\201@\216\200\202\361\202\305\202\340\223G\202\360\222\312\202\267\202\361\202\266\202\341\202\313\202\245\202\274\201I\201I\201v", (u_int)"\223G\214\343\213l\202\337\214R\222c\223\236\222\205\201I\201I", (u_int)"\033F5\227\253\224\365\033F3\201u\223G\202\314\226{\221\340\202\251\201c\212e\214R\222c\201A\211\344\202\252\221\340\202\311\215\207\227\254\202\271\202\346\201I\201I\201v", (u_int)"\033F5\227\253\224\365\033F3\201u\211\207\214R\202\252\223\236\222\205\202\267\202\351\202\334\202\305\217\343\227\244\222n\223_\202\360\216\347\202\350\202\253\202\351\202\314\202\276\201I\201I\201v",
    (u_int)"\033F5\227\253\224\365\033F3\201u\202\346\202\244\202\342\202\255\223\236\222\205\202\265\202\275\202\251\201I\201I\201v", (u_int)"\033F5\227\253\224\365\033F3\201u\220\355\227\315\202\315\220\256\202\301\202\275\201I\201@\221S\214R\224\275\214\202\202\311\210\332\202\352\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F4\227\253\224\365\033F3\201I\201@\223\246\202\263\202\361\202\274\201I\201I\201v", (u_int)"\033F4\346\342\211_\033F3\201u\211\344\202\252\226\275\202\311\202\251\202\246\202\304\202\340\202\261\202\261\202\315\216\347\202\350\222\312\202\267\201I\201I\201v",
    (u_int)"\033F4\212\326\211H\033F3\201u\212F\202\314\216\322\201I\201@\202\310\202\361\202\306\202\265\202\304\202\340\202\261\202\261\202\360\216\347\202\350\222\312\202\267\202\314\202\276\201I\201I\201v", (u_int)"\033F4\222\243\224\362\033F3\201u\226\354\230Y\202\307\202\340\201I\201@\216\200\202\361\202\305\202\340\223G\202\360\222\312\202\267\202\361\202\266\202\341\202\313\202\245\202\274\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F4\212\326\211H\033F3\201A\033F4\222\243\224\362\033F3\201A\033F4\346\342\211_\033F3\201c\202\334\202\263\202\311\226\234\220l\202\314\223G\202\346\201c\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5%s\033F3\201I\201@\223z\202\347\202\360\214\251\216\226\223\242\202\277\216\346\202\301\202\304\214\251\202\271\202\346\201I\201I\201v",
    (u_int)"\226\241\225\373\214\343\213l\202\337\214R\222c\223\236\222\205\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\221S\214R\223\313\214\202\201I\201@\223G\202\314\223a\202\360\210\352\213C\202\311\223\313\202\253\224j\202\352\201I\201I\201v", (u_int)"\033F4\227\253\224\365\033F3\201u\202\261\202\261\202\315\221\336\202\255\202\265\202\251\202\240\202\351\202\334\202\242\201c\201v", (u_int)"\033F4\227\253\224\365\033F3\221\340\201A\220\355\217\352\202\346\202\350\221\336\213p\201I\201I",
    (u_int)"\033F5\221\202\221\200\033F3\201u\202\250\202\314\202\352\201c\223\246\202\265\202\275\202\251\201c\201v", (u_int)"\033F5%s\033F3\201u\221S\214R\214}\214\202\202\271\202\346\201I\201@\223G\202\314\217\343\227\244\202\360\213\226\202\267\202\310\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\223\214\223\354\202\314\225\227\202\360\221\322\202\301\202\304\033F5\211\251\212W\033F3\214R\202\252\211\316\214v\202\360\216d\212|\202\257\202\351\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\273\202\352\202\334\202\305\211\275\202\306\202\265\202\304\202\340\216\235\202\277\212\254\202\246\202\346\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5\215E\226\276\033F3\201c\223\214\223\354\202\314\225\227\202\315\202\334\202\276\202\251\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\250\202\250\201I\201@\223\214\223\354\202\314\225\227\202\252\220\201\202\242\202\275\202\251\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\033F4\217\231\215W\033F3\201E\033F4\222\243\215P\033F3\227\274\214R\202\315\033F4\221\202\220m\033F3\202\314\214\343\213l\202\337\202\311\214\374\202\251\202\246\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\202\316\202\251\202\310\201I\201@\211\316\214v\202\252\223\307\202\334\202\352\202\304\202\242\202\275\202\306\202\242\202\244\202\314\202\251\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5\227\244\221\273\033F3\214R\212\357\217P\212J\216n\201I\201@\033F6\221\316\212\335\223\214\033F3\202\360\212m\225\333\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\227\244\221\273\033F3\201I\201@\033F6\221\316\212\335\223\214\221\244\033F3\202\360\212m\225\333\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\211\251\212W\033F3\214R\202\315\215\254\227\220\202\311\217\346\202\266\202\304\211\316\214v\202\314\217\200\224\365\202\360\220\256\202\246\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\222x\202\267\202\254\202\275\202\274\201c\033F5\215E\226\276\033F3\201c\201v",
    (u_int)"\033F5\211\251\212W\033F3\201u\211\316\214v\217\200\224\365\212\256\227\271\201I\201@\202\261\202\352\202\346\202\350\216\300\215s\202\311\210\332\202\351\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\211\344\202\252\221D\222c\202\252\201c\202\250\202\314\202\352\033F5\216\374\340\357\033F3\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\221S\214R\222c\224\275\214\202\201I\201@\202\261\202\314\222n\202\346\202\350\033F4\221\202\221\200\033F3\202\360\220\266\202\253\202\304\213A\202\267\202\310\201I\201I\201v", (u_int)"\033F4\221\202\230\241\033F3\201u\225\203\217\343\201I\201@\202\261\202\261\202\315\216\204\202\252\210\370\202\253\216\363\202\257\202\334\202\267\202\344\202\246\221\336\213p\202\360\201I\201I\201v",
    (u_int)"\033F4\221\202\221\200\033F3\201u\202\342\202\336\202\360\202\246\202\334\202\242\201I\201@\227\212\202\361\202\276\202\274\033F4\216q\212\272\033F3\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\221\340\223P\221\336\212J\216n\201I\201I", (u_int)"\033F5%s\033F3\201u\212F\202\314\216\322\201I\201@\033F4\221\202\221\200\033F3\202\360\223\246\202\267\202\305\202\310\202\242\202\274\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\221\340\221\336\213p\201I\201I",
    (u_int)"\033F5%s\033F3\201u\202\250\202\314\202\352\201c\223\246\202\252\202\265\202\275\202\251\201c\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\221S\214R\223\313\214\202\201I\201@\211\344\202\252\214R\202\314\225\220\210\320\202\360\214\251\202\271\202\302\202\257\202\346\201I\201I\201v", (u_int)"\215\266\227\203\202\311\033F4\223G\212\357\217P\225\224\221\340\033F3\217o\214\273\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\217\231\215W\033F3\201E\033F5\222\243\215P\033F3\227\274\214R\202\315\215\266\227\203\202\314\211\207\214\354\202\311\202\334\202\355\202\352\201I\201I\201v",
    (u_int)"\033F4%s\033F3\201u\202\316\202\251\202\310\201I\201@\211\316\214v\202\252\223\307\202\334\202\352\202\304\202\242\202\275\202\306\202\242\202\244\202\314\202\251\201I\201I\201v", (u_int)"\215\266\227\203\221D\222c\211\212\217\343\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\202\265\202\334\202\301\202\275\201I\201@\202\261\202\352\202\360\221_\202\301\202\304\202\250\202\301\202\275\202\251\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\211\344\202\252\221D\222c\202\252\201c\202\250\202\314\202\352\033F4\216\374\340\357\033F3\201I\201I\201v",
    (u_int)"\214\343\225\373\202\311\033F5\226\241\225\373\211\207\214R\033F3\223\236\222\205\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\202\261\202\352\202\305\220\355\213\265\202\315\214\334\225\252\201I\201@\221S\214R\201A\216\200\227\315\202\360\202\302\202\255\202\271\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\221S\214R\215U\214\202\212J\216n\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\223G\202\314\216\345\227\315\202\315\215\266\211E\227\274\227\203\202\311\225\252\216U\202\265\202\304\202\242\202\351\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5\216\374\340\357\033F3\214R\202\315\216\350\224\226\202\310\223G\222\206\211\233\214R\202\360\217P\214\202\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\211\251\212W\033F3\214R\202\315\212\324\223\271\202\360\224\262\202\257\202\304\223G\221\244\226\312\202\360\223\313\202\257\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\227\244\221\273\033F3\201E\033F5\230C\226\326\033F3\201E\033F5\221\276\216j\216\234\033F3\214R\202\315\226h\214\344\202\311\220\352\224O\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\212\330\223\226\033F3\214R\202\315\033F5\221\276\216j\216\234\033F3\202\314\211\207\214\354\202\311\214\374\202\251\202\246\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5\222\366\225\201\033F3\214R\202\315\033F5%s\033F3\202\314\211\207\214\354\202\311\214\374\202\251\202\246\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\223G\226{\220w\202\252\216\350\224\226\202\311\202\310\202\301\202\275\202\274\201I\201@\215s\202\257\201I\201@\033F4\222\243\227\311\033F3\201I\201I\201v", (u_int)"\226{\220w\223\214\202\311\033F4\223G\212\357\217P\225\224\221\340\033F3\217o\214\273\201I\201I", (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\201I\201@\211\344\202\252\214N\202\360\202\250\216\347\202\350\202\271\202\346\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\033F5%s\033F3\223a\201I\201@\211\344\202\252\214N\202\360\202\250\216\347\202\350\202\255\202\276\202\263\202\352\201I\201I\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\203`\203b\201I\201@\221\235\211\207\225\224\221\340\202\252\223\236\222\205\202\265\202\275\202\251\201c\201v", (u_int)"\033F4\221\202\221\200\033F3\201u\221S\214R\201I\201@\210\352\213C\202\311\215U\202\337\202\240\202\252\202\352\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\217\237\202\277\202\360\217\305\202\301\202\275\202\310\033F4\221\202\221\200\033F3\201c\215s\202\257\201I\201@\033F5\212\303\224J\033F3\201I\201I\201v",
    (u_int)"\033F5%s\033F3\201u\351\260\202\311\033F4\222\243\227\311\033F3\202\252\202\250\202\351\202\310\202\347\202\316\201A\214\340\202\311\202\315\033F5\212\303\224J\033F3\202\252\202\250\202\351\202\355\201I\201I\201v", (u_int)"\033F6\224G\220{\214\373\033F3\213\222\223_\212\327\227\216\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\211\304\214\362\223\325\033F3\201I\201@\033F5\221\202\220m\033F3\201I\201@\223G\227\274\227\203\202\360\210\352\213C\202\311\223\313\202\253\224j\202\352\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\033F5\223T\350\350\033F3\214R\202\315\222\206\211\233\202\360\214\230\216\347\202\271\202\346\201I\201I\201v",
    (u_int)"\033F4\212\330\223\226\033F3\214R\201A\215\266\227\203\220\355\220\374\202\311\210\332\223\256\222\206\201I\201I", (u_int)"\033F4\222\366\225\201\033F3\214R\201A\211E\227\203\220\355\220\374\202\311\210\332\223\256\222\206\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\223G\226{\220w\202\252\216\350\224\226\202\311\202\310\202\301\202\275\202\274\201I\201@\215s\202\257\201I\201@\033F5\222\243\227\311\033F3\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\203`\203b\201I\201@\221\235\211\207\225\224\221\340\202\252\223\236\222\205\202\265\202\275\202\251\201c\201v",
    (u_int)"\033F5\221\202\221\200\033F3\201u\221S\214R\201I\201@\210\352\213C\202\311\215U\202\337\202\240\202\252\202\352\201I\201I\201v", (u_int)"\033F4%s\033F3\201u\217\237\202\277\202\360\217\305\202\301\202\275\202\310\033F5\221\202\221\200\033F3\201c\215s\202\257\201I\201@\033F4\212\303\224J\033F3\201I\201I\201v", (u_int)"\033F6\215\207\224\354\217\351\033F3\223\354\202\311\223G\212\357\217P\225\224\221\340\217o\214\273\201I\201I", (u_int)"\033F4%s\033F3\201u\351\260\202\311\033F5\222\243\227\311\033F3\202\252\202\250\202\351\202\310\202\347\202\316\201A\214\340\202\311\202\315\033F4\212\303\224J\033F3\202\252\202\250\202\351\202\355\201I\201I\201v",
    (u_int)"\033F6\215\207\224\354\217\351\033F3\212\327\227\216\201I\201I", (u_int)"\033F5%s\033F3\201u\033F5\216\374\340\357\033F3\201E\033F5\230C\226\326\033F3\227\274\214R\202\315\033F4\212\326\211H\033F3\214R\202\360\225\357\210\315\202\271\202\346\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\221\276\216j\216\234\033F3\201E\033F5\212\303\224J\033F3\227\274\214R\202\315\033F6\222\206\211\233\213\222\223_\033F3\202\360\214\230\216\347\201I\201I\201v", (u_int)"\033F5%s\033F3\201u\033F5\227\244\221\273\033F3\214R\202\315\033F4\222\243\224\362\033F3\214R\202\314\220N\215U\202\311\224\365\202\246\202\346\201I\201I\201v",
    (u_int)"\033F4\222\243\224\362\033F3\201u\202\346\202\255\202\340\214Z\216\322\202\360\201c\214\340\225\272\202\307\202\340\201I\201@\212o\214\345\202\265\202\342\202\252\202\352\201I\201I\201v", (u_int)"\033F4\212\326\211H\033F3\201u\202\346\202\255\202\340\211\344\202\252\221\247\216q\202\360\201c\214\340\225\272\202\307\202\340\201I\201@\212o\214\345\202\271\202\242\201I\201I\201v", (u_int)"\033F4\212\326\211H\033F3\201u\202\346\202\255\202\340\033F4\227\203\223\277\033F3\202\360\201c\214\340\225\272\202\307\202\340\201I\201@\212o\214\345\202\271\202\242\201I\201I\201v", (u_int)"\033F5\230C\226\326\033F3\214R\214\343\225\373\202\311\033F4\223G\221\235\211\207\225\224\221\340\033F3\217o\214\273\201I\201I",
    (u_int)"\033F5\227\244\221\273\033F3\201u\211\344\202\311\224\351\215\364\202\240\202\350\201I\201@\033F4\222\243\224\362\033F3\214R\202\314\224w\214\343\202\311\211\361\202\350\215\236\202\336\202\274\201I\201I\201v", (u_int)"\033F5\227\244\221\273\033F3\221\340\201A\033F4\222\243\224\362\033F3\214R\214\343\225\373\202\311\223\236\222\205\201I\201I", (u_int)"\033F4\222\243\224\362\033F3\214R\220w\211c\224\355\212Q\220r\221\345\201I\201I", (u_int)"\033F5\227\244\221\273\033F3\201u\215\254\227\220\202\311\217\346\202\266\202\304\033F4\222\243\224\362\033F3\214R\202\360\237r\226\305\202\271\202\346\201I\201I\201v",
    (u_int)"\223G\211\207\214R\225\224\221\340\223\236\222\205\201I\201I", (u_int)"\033F5\212\326\211H\033F3\214R\201A\033F4\216\374\340\357\033F3\201E\033F4\230C\226\326\033F3\214R\202\314\213\262\214\202\202\311\202\346\202\350\213\352\220\355\201I\201I", (u_int)"\033F5\227\253\224\365\033F3\201u\033F5\346\342\211_\033F3\201I\201@\033F4\230C\226\326\033F3\214R\214\343\225\373\202\360\223\313\202\242\202\304\033F5\212\326\211H\033F3\214R\202\360\213~\202\246\201I\201I\201v", (u_int)"\033F5\227\253\224\365\033F3\201u\033F5\211\251\222\211\033F3\201E\033F5\224n\222\264\033F3\227\274\214R\202\315\033F6\222\206\211\233\213\222\223_\033F3\202\360\222D\216\346\201I\201I\201v",
    (u_int)"\033F5\227\253\224\365\033F3\201u\033F5\222\243\224\362\033F3\214R\202\315\033F4\227\244\221\273\033F3\214R\202\360\223\313\202\253\224j\202\350\223G\226{\220w\202\360\226\332\216w\202\271\201I\201I\201v", (u_int)"\033F5\222\243\224\362\033F3\201u\202\346\202\255\202\340\214Z\216\322\202\360\201c\214\340\225\272\202\307\202\340\201I\201@\212o\214\345\202\265\202\342\202\252\202\352\201I\201I\201v", (u_int)"\033F5\212\326\211H\033F3\201u\202\346\202\255\202\340\033F5\227\203\223\277\033F3\202\360\201c\214\340\225\272\202\307\202\340\201I\201@\212o\214\345\202\271\202\242\201I\201I\201v", (u_int)"\226{\220w\223\214\202\311\223G\225\224\221\340\217\343\227\244\201I\201I",
    (u_int)"\033F5\222\243\224\362\033F3\201u\203`\203b\201c\201I\201@\033F5\214\265\212\347\033F3\221\340\201I\201@\226{\220w\202\314\226h\214\344\202\311\211\361\202\352\201I\201I\201v", (u_int)"\033F4\227\244\221\273\033F3\201u\033F5\222\243\224\362\033F3\214R\202\314\224\365\202\246\202\252\212\303\202\255\202\310\202\301\202\275\202\310\201c\201v", (u_int)"\033F4\227\244\221\273\033F3\201u\033F4\225\232\225\272\225\224\221\340\033F3\202\360\033F5\222\243\224\362\033F3\214R\202\314\214\343\225\373\202\311\211\361\202\271\201I\201I\201v", (u_int)"\033F5\222\243\224\362\033F3\214R\220w\211c\214\343\225\373\202\311\211\316\202\314\216\350\201I\201I",
    (u_int)"\033F5\222\243\224\362\033F3\214R\220w\211c\224\355\212Q\220r\221\345\201I\201I", (u_int)"\033F4\227\244\221\273\033F3\201u\215\254\227\220\202\311\217\346\202\266\202\304\033F5\222\243\224\362\033F3\214R\202\360\237r\226\305\202\271\202\346\201I\201I\201v", (u_int)"\033F5\222\243\224\362\033F3\201u\202\250\202\314\202\352\033F4\227\244\221\273\033F3\201I\201I\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\211\344\202\252\220\316\225\272\224\252\220w\201c\214\251\224j\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\202\251\202\310\201H\201v",
    (u_int)"\226\241\225\373\211\207\214R\225\224\221\340\223\236\222\205\201I\201I", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\202\334\202\270\202\315\033F6\237\315\220\205\223\354\212\335\033F3\202\314\223G\220\250\202\360\221|\223\242\202\267\202\351\201I\201I\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\033F5\346\342\211_\033F3\201E\033F5\224n\222\264\033F3\201E\033F5\211\251\222\211\033F3\214R\201I\201@\215U\214\202\202\360\212J\216n\202\271\202\346\201I\201I\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\033F5\212\326\211H\033F3\201E\033F5\222\243\224\362\033F3\227\274\214R\202\315\223G\214R\202\314\223n\211\315\202\360\213\226\202\267\202\310\201I\201I\201v",
    (u_int)"\033F5\222\243\224\362\033F3\201u\223G\202\252\202\277\202\301\202\306\202\340\202\271\202\337\202\304\202\261\202\313\202\245\202\310\201c\201v", (u_int)"\033F5\222\243\224\362\033F3\201u\226\354\230Y\202\307\202\340\201I\201@\202\261\202\301\202\277\202\251\202\347\215U\202\337\215\236\202\336\202\274\201I\201@\221\261\202\257\201I\201I\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\033F5\222\243\224\362\033F3\223a\201I\201@\202\273\202\352\202\315\223G\202\314\214v\227\252\202\311\202\262\202\264\202\351\201I\201I\201v", (u_int)"\033F5\222\243\224\362\033F3\214R\214\343\225\373\202\311\033F4\223G\225\232\225\272\033F3\217o\214\273\201I\201I",
    (u_int)"\033F5\222\243\224\362\033F3\201u\202\250\202\314\202\352\201I\201@\214\306\221\247\202\310\220^\216\227\202\265\202\342\202\252\202\301\202\304\201I\201I\201v", (u_int)"\033F5\227\253\224\365\033F3\201u\033F5%s\033F3\201I\201@\211\275\202\306\202\265\202\304\202\340\033F5\222\243\224\362\033F3\202\360\213~\202\244\202\314\202\276\201I\201I\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\033F5\212\326\211H\033F3\214R\201I\201@\215U\220\250\202\311\223]\202\266\201A\223G\211E\227\203\202\360\223\313\202\253\225\366\202\271\201v", (u_int)"\033F5\217\224\212\213\227\272\033F3\201u\033F5\233I\210\333\033F3\201I\201@\033F5\351\260\211\204\033F3\201I\201@\215U\214\202\202\360\212J\216n\202\271\202\346\201I\201I\201v",
    (u_int)"\033F5\221\202\221\200\033F3\201u\215\266\211E\227\274\227\203\215U\214\202\212J\216n\201I\201@\223G\220i\223\374\213\222\223_\202\360\225\225\215\275\202\271\202\346\201I\201I\201v", (u_int)"\033F5\221\202\221\200\033F3\201u\222\206\211\233\202\314\214R\202\315\213\264\202\360\214\230\216\347\201I\201@\223G\202\314\220N\223\374\202\360\213\226\202\267\202\310\201I\201I\201v", (u_int)"\215\266\211E\227\274\227\203\220i\214R\217\207\222\262\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\223G\202\314\224\365\202\246\202\252\224\226\202\267\202\254\202\351\201c\201v",
    (u_int)"\033F4\217\224\212\213\227\272\033F3\201u\033F4\233I\210\333\033F3\201I\201@\033F4\351\260\211\204\033F3\201I\201@\215U\214\202\202\360\212J\216n\202\271\202\346\201I\201I\201v", (u_int)"\215\266\211E\227\274\227\203\214R\214\343\225\373\202\311\223G\225\232\225\272\217o\214\273\201I\201I", (u_int)"\033F5\221\202\221\200\033F3\201u\202\342\202\315\202\350\223G\202\314\214v\227\252\202\251\201I\201I\201v", (u_int)"\223G\234W\225\272\225\224\221\340\221\275\220\224\212m\224F\201I\201I"
#endif
};
/* .data 20 B */
static u_int name_table[5] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Brother", (u_int)"Zhang Fei", (u_int)"Cao Cao", (u_int)"Brother Dun",
    (u_int)"Lord %s\033F3"
#else
    (u_int)"\214Z\216\322", (u_int)"\227\203\223\277", (u_int)"\226\320\223\277", (u_int)"\223\325\214Z",
    (u_int)"%s\033F3\223a"
#endif
};
/* .data 1416 B */
static u_int situ_mes_data[354] = {
    0x00090000, 0x00000100, 0x0000180d, 0x180d0000,
    0x00000000, 0x0000180d, 0x180d0000, 0x00000000,
    0x0000180d, 0x180d0000, 0x00000000, 0x0000180a,
    0x180a0000, 0x00040000, 0x0000180a, 0x00070004,
    0x00040100, 0x00000009, 0x00090004, 0x00040000,
    0x0000180a, 0x00070104, 0x00040100, 0x01000007,
    0x00090004, 0x02040100, 0x00000007, 0x180a0004,
    0x00040000, 0x0000180a, 0x180a0004, 0x00040000,
    0x0000180a, 0x180a0004, 0x00040000, 0x00011809,
    0x18090004, 0x00040001, 0x01000009, 0x000b0003,
    0x00030100, 0x0100000b, 0x180d0003, 0x00030000,
    0x0000180d, 0x180d0003, 0x00030000, 0x0000180d,
    0x180d0003, 0x00030000, 0x0000180d, 0x000b0203,
    0x00030000, 0x0000180d, 0x180d0003, 0x00030000,
    0x0100000b, 0x000b0003, 0x00030100, 0x0100000b,
    0x000b0003, 0x00030000, 0x0000180d, 0x180d0003,
    0x00030000, 0x0000180d, 0x18090003, 0x00030000,
    0x00001809, 0x18090003, 0x00030000, 0x00001809,
    0x000b0003, 0x00010100, 0x00001808, 0x00080001,
    0x00010100, 0x00000008, 0x00080001, 0x00010000,
    0x01000008, 0x180d0001, 0x00010000, 0x0000180d,
    0x180d0001, 0x00010000, 0x0000180d, 0x180d0001,
    0x00000000, 0x00001809, 0x18090000, 0x00000100,
    0x00001809, 0x18090000, 0x00000000, 0x01001809,
    0x18090000, 0x00000100, 0x01001809, 0x18090000,
    0x00000000, 0x00001809, 0x00090000, 0x00000100,
    0x00001809, 0x18090000, 0x00000000, 0x00001809,
    0x000b0003, 0x00000100, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x01000009,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x00090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x00090000, 0x00000100, 0x01000009, 0x18090000,
    0x00000100, 0x00001809, 0x180d0000, 0x00000000,
    0x00001809, 0x180a0004, 0x00000100, 0x0000000b,
    0x000b0000, 0x00040000, 0x00000009, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x01001809, 0x18090000, 0x00000100, 0x00001809,
    0x180d0000, 0x00000000, 0x00001809, 0x18090000,
    0x00000100, 0x01000009, 0x00090000, 0x00000100,
    0x00001809, 0x180a0000, 0x00000100, 0x01000009,
    0x18090000, 0x00000100, 0x01001809, 0x18090000,
#if DW2_REGION >= DW2_REGION_US
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
#else
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
#endif
    0x01000009, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00000000, 0x0100180a, 0x18090000,
    0x00000000, 0x01001809, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000000, 0x00001809,
    0x00090000, 0x00000100, 0x01001809, 0x18090000,
    0x00030000, 0x0000000b, 0x18080001, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x180b0003,
    0x00030100, 0x0000180b, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x18070004,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x01000009, 0x18070004, 0x00000000, 0x00000009,
    0x18090000, 0x00000000, 0x00001809, 0x180b0003,
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
    0x01000009, 0x180d0000, 0x00000000, 0x00001809,
    0x00090000, 0x00000100, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00030100, 0x0000180b, 0x000b0003,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x00001809, 0x180b0003, 0x00000000, 0x00001809,
    0x18070004, 0x00040000, 0x01000007, 0x18090000,
    0x00000100, 0x01001809, 0x00090000, 0x00000100,
    0x01000009, 0x18070004, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x000b0000,
    0x00000000, 0x00001809, 0x00080001, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00030000, 0x0100000b, 0x18090000, 0x00000100,
    0x00000009, 0x00070004, 0x00000100, 0x01001809,
    0x00090000, 0x00030100, 0x0100000b, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x00001809, 0x18090000, 0x00030000, 0x0100000b,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x000b0003, 0x00030100,
    0x0000180b, 0x18090000, 0x00000000, 0x00001809,
    0x00090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x01000009,
    0x18090000, 0x00000000, 0x01001809, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x01001809, 0x00090000, 0x00000100, 0x00001809,
    0x18090000, 0x00000100, 0x01000009, 0x18090000,
    0x00000000, 0x01000009
};
/* .data 2176 B */
u_int scenario_data[544] = {
    0x00060503, 0x01d90126, 0x01160130, 0x00c201a6,
    0x01a6018a, 0x012601dd, 0x02560208, 0x130c0701,
    0x06010b00, 0x0c010b0c, 0x08110a01, 0x05010d02,
    0x0e031110, 0x0c130401, 0x00000f04, 0x00000000,
    0xf61400f6, 0x00d81400, 0x1400d814, 0x00000000,
    0x015e0000, 0x01c201c2, 0x015e01c2, 0x015e015e,
    0x015e015e, 0x0000015e, 0x02260000, 0x01c201c2,
    0x015e01c2, 0x015e015e, 0x015e015e, 0x0000015e,
    0x0a0e0000, 0x00010e01,
    [48] = 0x01010000, 0x00020100, 0x01000301, 0x0a010006,
    0x000b0100, 0x01000c01, 0x02010101, 0x01030101,
    0x01010601, 0x0b01010a, 0x010c0101,
    [68] = 0x00060304, 0x019e0142, 0x007c00b6, 0x01c2023f,
    0x023e0096, 0x0096020a, 0x00f50178, 0x100d0201,
    0x0d010b06, 0x0c070407, 0x12170c01, 0x0a010d08,
    0x0e091706, 0x06150301, 0x08010f0a, 0x100b0a0f,
    0xfb140afb, 0x0ae2140a, 0x1e0ae21e, 0x00000000,
    0x015e0000, 0x01c2015e, 0x01c201c2, 0x015e015e,
    0x015e015e, 0x0000015e, 0x02260000, 0x01c201c2,
    0x01c201c2, 0x015e015e, 0x015e015e, 0x00000226,
    0x0a100000, 0x00010f07, 0x00c80100, 0x01000101,
    0xc80100c9, 0x02010102, 0x0001c901,
    [116] = 0x00010000, 0x00050100, 0x01000601, 0x08010007,
    0x00090100, 0x01000a01, 0x0501000d, 0x01060101,
    0x01010701, 0x09010108, 0x010a0101, 0x00010d01,
    [136] = 0x00030400, 0x028a00ac, 0x0258017f, 0x01a601f3,
    0x00000000, 0x00000000, 0x00000000, 0x1a070a01,
    0x02010b0c, 0x0c0d180f, 0x11140100, 0x00000d0f,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x001e1400, 0x14ec1e14, 0x2814ec28, 0x00000000,
    0x01c20000, 0x01c201c2, 0x01c201c2, 0x01c201c2,
    0x01c200fa, 0x0000015e, 0x02260000, 0x02260226,
    0x02260226, 0x01c201c2, 0x01c2015e, 0x0000015e,
#if DW2_REGION >= DW2_REGION_US
    0x0f110000, 0x00010d05, 0x000c0100, 0x01000d01,
#else
    0x0f100000, 0x00010d05, 0x000c0100, 0x01000d01,
#endif
    0x0d01010c, 0x00000001,
    [184] = 0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01001201, 0x02010101, 0x01030101,
    0x01010401, 0x12010105, 0x00000001,
    [204] = 0x00000002,
    [220] = 0x001e1400, 0x14ec1e14, 0x2814ec28, 0x00000000,
    0x01c20000, 0x02260226, 0x01c20226, 0x015e01c2,
    0x015e015e, 0x0000015e, 0x028a0000, 0x02260226,
    0x02260226, 0x02260226, 0x02260226, 0x00000226,
    0x0a0b0000, 0x0001090b, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01010101, 0x03010102,
    0x01040101, 0x00010501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x01010100, 0x01010201, 0x04010103, 0x00000001,
    [272] = 0x00000001,
#if DW2_REGION >= DW2_REGION_US
    [288] = (u_int)OptionOpEdCommonPut + 0x35d, 0x1ef61e14, 0x2814ec32, 0x00000000,
#else
    [288] = (u_int)OptionOpEdInput + 0x8d, 0x1ef61e14, 0x2814ec32, 0x00000000,
#endif
    0x01c20000, 0x02260226, 0x02260226, 0x01c20226,
    0x01c201c2, 0x000001c2, 0x028a0000, 0x02260226,
    0x02260226, 0x02260226, 0x0226028a, 0x00000226,
#if DW2_REGION >= DW2_REGION_US
    0x070b0000, 0x00010b0b, 0x00010100, 0x01000201,
#else
    0x060a0000, 0x00010b0b, 0x00010100, 0x01000201,
#endif
    0x04010003, 0x00050100, 0x01010101, 0x03010102,
    0x01040101, 0x00010501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01020101, 0x03010202, 0x02040102,
    0x00020501,
    [340] = 0x00040001, 0x027101ea, 0x01ea0271, 0x0271021c,
    0x021c0271, 0x00000000, 0x00000000, 0x19160801,
    0x09010d12, 0x0e131619, 0x19140a01, 0x0e010b10,
    0x0c111419, 0x00000000, 0x00000000, 0x00000000,
    0x05281e05, 0x1ef6281e, 0x321ef632, 0x00000000,
    0x02260000, 0x01c201c2, 0x01c201c2, 0x01c2028a,
    0x01c201c2, 0x0000015e, 0x02260000, 0x01c201c2,
    0x01c201c2, 0x01c2028a, 0x01c201c2, 0x000001c2,
    0x100c0000, 0x00010d0b, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01020101, 0x03010202,
    0x02040102, 0x00020501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x02010201, 0x02030102,
    0x01020401, 0x06010205, 0x00000002,
    [408] = 0x00000201,
    [424] = 0x0532280a, 0x2800281e, 0x321ef63c, 0x00000000,
    0x02260000, 0x02260226, 0x02260226, 0x01c20226,
    0x01c201c2, 0x000001c2, 0x02260000, 0x02260226,
    0x02260226, 0x02260226, 0x015e015e, 0x0000015e,
#if DW2_REGION >= DW2_REGION_US
    0x090c0000, 0x00010d0d, 0x00010100, 0x01000201,
#else
    0x090b0000, 0x00010d0d, 0x00010100, 0x01000201,
#endif
    0x04010003, 0x00050100, 0x01000601, 0x02010201,
    0x02030102, 0x01020401, 0x06010205, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x02010201, 0x02030102,
    0x01020401, 0x06010205, 0x00000002,
    [476] = 0x00030002, 0x011700f1, 0x014501fc, 0x00c80177,
    0x00000000, 0x00000000, 0x00000000, 0x0b0a0d00,
    0x11000d16, 0x0e170d14, 0x080f0400, 0x00000f18,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    (u_int)qsort + 0x2b0, 0x1e003228, 0x321e0032, 0x00000000,
#else
    (u_int)_dtoa_r + 0xe88, 0x1e003228, 0x321e0032, 0x00000000,
#endif
    0x02260000, 0x02260226, 0x02260226, 0x02260226,
    0x02260226, 0x0000015e, 0x02260000, 0x02260226,
    0x02260226, 0x02260226, 0x02260226, 0x0000015e,
    0x0c110000, 0x00010f0d, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01000601, 0x02010201,
    0x02030102, 0x01020401, 0x06010205, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x01010007, 0x02020102,
    0x01020301, 0x05010204, 0x02060102, 0x00020701
};
#if DW2_REGION >= DW2_REGION_US
/* .data 816 B */
u_int situ_save_data[204] = {
#else
/* .data 1088 B */
u_int situ_save_data[272] = {
#endif
    0
};
#if DW2_REGION >= DW2_REGION_US
/* .data 2296 B */
u_int situation_data[574] = {
#else
/* .data 2576 B */
u_int situation_data[644] = {
#endif
    0
};
#if DW2_REGION >= DW2_REGION_US
/* .bss 24 B, size from next symbol */
static u_char situ_name_work[24];
/* .bss 256 B, size from next symbol */
static u_char situ_message_work[256];
#endif
