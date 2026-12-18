#ifndef _DLLS_6_H
#define _DLLS_6_H

#include "PR/ultratypes.h"
#include "game/objects/object.h"
#include "dll_def.h"

typedef struct {
    u16 bankAndClipID; //bankID (1 bit), clipID (15 bit)
    u8 volume;
    u8 minVolume; //Minimum volume when applying distance-based falloff
    u8 pitch; //100 for base pitch (default: 0 interpretted as 100)
    u8 pan;
    u8 unk6; //reverb strength?
    u8 volumeFalloff; //flags? Enables volume falloff
    u16 pad8;
    u16 falloffNear; //max volume used when within this radius
    u16 falloffFar; //0 volume used when outside this radius (or linear fade in when between near/far radii)
} SoundDef;

enum SoundID {
    //0x02 loops
    //0x03 loops
    //0x04 loops
    //0x05 loops
    //0x06 loops
    SOUND_7 = 0x07,                        //Some wood cracking followed by water splashing?
    SOUND_8_Shivering = 0x08,              //Shivering Cold or Scared 

    SOUND_0D_Keep_Quiet = 0x0D,            //"Shh, keep quiet!" (SHW intro)
    SOUND_0E_Sneak_By = 0x0E,              //"He's on his own! Maybe we can sneak by."

    SOUND_10 = 0x10,            
    SOUND_11 = 0x11,      

    SOUND_15_Heavy_Stone_Moving = 0x15,    // used by door to Randorn's hall

    SOUND_18 = 0x18, //empty?

    SOUND_1A = 0x1A,        
    SOUND_1B = 0x1B,     
    SOUND_1C = 0x1C,          
    
    SOUND_1E = 0x1E,
    SOUND_1F = 0x1F,
    SOUND_20_Sabre_Heel = 0x20,            //"*whistle* Here boy!"
    SOUND_21_Sabre_Find = 0x21,            //"Seek it out!"
    SOUND_22_Sabre_Flame = 0x22,           //"Chase!"
    SOUND_23_Sabre_Distract = 0x23,        //"Distract 'em!"
    SOUND_24_Sabre_Guard = 0x24,           //"Look after it!"
    SOUND_25_Sabre_Fetch = 0x25,           //"Fetch!" (play command) 

    SOUND_27 = 0x27,      

    SOUND_32_Sniff = 0x32,                 //(?) Tricky sniff while using Find? 
    
    SOUND_34_Tricky_Low_Growl = 0x34,      //Tricky growl, don't hit him!
    SOUND_35_Tricky_Growl = 0x35,          //Tricky growl, stop hitting him!
    SOUND_36_Tricky_Aggro = 0x36,          //Tricky growl, now you've done it...
    SOUND_37_Tricky_Snarl = 0x37,          //Tricky RRow!!!! He's going to bite you
    SOUND_38_Tricky_Quick_Snarl = 0x38,    //Tricky quick RRow!! why does he have so many mad sounds ??
    SOUND_39_Tricky_Slow_Snarl = 0x39,     //Tricky low & slow, starting to think he's all talk
    SOUND_3A_Tricky_Quick_Whimper = 0x3A,  //Tricky whimper fast
    SOUND_3B_Tricky_Whimper = 0x3B,        //Tricky whimper
    SOUND_3C_Tricky_Cry = 0x3C,            //Tricky Cry
    SOUND_3D_Tricky_Long_Cry = 0x3D,       //Tricky Cry  a lot
    SOUND_3E_Tricky_Whine = 0x3E,          //Tricky dog-like whine
    SOUND_3F_Tricky_Roar = 0x3F,           //Tricky failed wimpy roar       
    SOUND_40 = 0x40,               
    SOUND_41 = 0x41,              
    SOUND_42 = 0x42,                   
    SOUND_43 = 0x43,                   
    SOUND_44 = 0x44,                       //very gentle water splash?
    SOUND_45 = 0x45,                       //very gentle water splash?
    SOUND_46_Bark = 0x46,                  //high pitched bark
    SOUND_47_Shuffling_Loop = 0x47,        //quick, light shuffling sound
    SOUND_48_Dig_Loop = 0x48,              //Tricky digging sound looped
    SOUND_49 = 0x49,                   //silent
    SOUND_4A_Tricky_Snarl = 0x4A,          //Tricky RRow!!!! He's going to bite you 
    SOUND_4B_Tricky_Quick_Snarl = 0x4B,    //Tricky quick RRow!! why does he have so many mad sounds ??
    SOUND_4C_Tricky_Growl = 0x4C,          //Tricky growl, stop hitting him!
    SOUND_4D_Tricky_Growl = 0x4D,          //same sound as above?
    SOUND_4E_Tricky_Slow_Snarl = 0x4E,     //Tricky low & slow, starting to think he's all talk
    SOUND_4F_Bassy_Pulse_Loop = 0X4F,      //wWwWwWwWwWwWwWwWwWwWwWwWwWw

    SOUND_53_General_Scales_Hurt = 0x53,   //Unsure if this is actually General Scales, but it sounds like him!
    SOUND_54_General_Scales_Hurt = 0x54,
    SOUND_55_General_Scales_Hurt = 0x55,
    SOUND_56_General_Scales_Hurt = 0x56,
    SOUND_57_Dinosaur_Death_Roar = 0x57,
    SOUND_58_Water_Splash = 0x58,          //Water Splash
    SOUND_59_Rattling = 0x59,              //sounds like 0x08 but higher pitch kinda
    SOUND_5A_SandWorm_Roar = 0X5A,         //CCsandwormBoss
    SOUND_5B_SandWorm_Roar = 0X5B,         //CCsandwormBoss
    SOUND_5C = 0X5C,                       //
    SOUND_5D = 0x5D,                       //
    SOUND_5E_Bubbling = 0x5E,              //does not loop
    SOUND_5F = 0X5F,                       //distant and long roar
    SOUND_60 = 0X60,                       //some kind of creature bellowing?
    SOUND_61_Footstep_Soft = 0x61,         //Soft ground (soil/grass/gravel/etc.) [FOOTSTEP FOLEY]
    SOUND_62_Footstep_Soft = 0x62,         //Soft ground (soil/grass/gravel/etc.) [FOOTSTEP FOLEY]
    SOUND_63_Footstep_Firm = 0x63,         //Harder ground                        [FOOTSTEP FOLEY]
    SOUND_64_Footstep_Firm = 0x64,         //Harder ground                        [FOOTSTEP FOLEY]
    SOUND_65_Footstep_Snow = 0x65,         //Crunchy snow compacting underfoot    [FOOTSTEP FOLEY]
    SOUND_66_Footstep_Snow = 0x66,         //Crunchy snow compacting underfoot    [FOOTSTEP FOLEY]
    SOUND_67_Footstep_Grit = 0x67,         //Rough terrain                        [FOOTSTEP FOLEY]
    SOUND_68_Footstep_Grit = 0x68,         //Rough terrain                        [FOOTSTEP FOLEY]
    SOUND_69_Footstep_Wood_Creaky = 0x69,  //Creaky old wood                      [FOOTSTEP FOLEY]
    SOUND_6A_Footstep_Wood_Creaky = 0x6A,  //Creaky old wood                      [FOOTSTEP FOLEY]
    SOUND_6B_Footstep_Wood_Solid = 0x6B,   //Hardwood (ladders etc.)              [FOOTSTEP FOLEY]
    SOUND_6C_Footstep_Wood_Solid = 0x6C,   //Hardwood (ladders etc.)              [FOOTSTEP FOLEY]
    SOUND_6D_Footstep_Water_Wade = 0x6D,   //Deeper water                         [FOOTSTEP FOLEY]
    SOUND_6E_Footstep_Water_Wade = 0x6E,   //Deeper water                         [FOOTSTEP FOLEY]
    SOUND_6F_Footstep_Water_Puddle = 0x6F, //Soggy footstep                       [FOOTSTEP FOLEY]
    SOUND_70_Footstep_Water_Puddle = 0x70, //Soggy footstep                       [FOOTSTEP FOLEY]
    SOUND_71_Water_Move = 0x71,            //Water is moved 
    SOUND_72_Water_Wave = 0x72,            //Water is moved So hard it makes a wave
    SOUND_73_Thunder = 0x73,               //
    SOUND_74_Windy_Loop = 0x74,            //I am blown away
    SOUND_75 = 0x75,                       //sounds like a quick splash
    SOUND_76 = 0X76,                       //
    SOUND_77_Chime_Loop = 0x77,            //The ice cream truck is here!
    
    SOUND_7C_CloudRunner_Hurt = 0x7C,      //during galleon fight
    SOUND_7D_CloudRunner_Hurt = 0x7D,      //during galleon fight
    SOUND_7E_Wooden_Creaking = 0x7E,       //galleon ambiance, i think?
    SOUND_7F_Wooden_Creaking = 0x7F,       //galleon ambiance, i think?
    SOUND_80 = 0x80,                       //some kind of Loud crash/cannot shot sound
    SOUND_81_QEarthWalker_Thanks = 0x81,   //"Thank you, Fox"
    SOUND_82_Bassy_Pulse_Loop = 0X82,      //wWwWwWwWwWwWwWwWwWwWwWwWwWw
    SOUND_83_Snore = 0x83,                 //      
    SOUND_84_Breathy_Snore = 0x84,         //
    SOUND_85_Waking_Groan = 0x85,          //
    SOUND_86 = 0x86,                       //step
    SOUND_87 = 0x87,                       //step
    SOUND_88 = 0x88,                       //step
    SOUND_89 = 0x89,                       //step
    SOUND_8A = 0x8A,                       //step
    SOUND_8B = 0x8B,                       //step
    SOUND_8C_Baby_CloudRunner = 0x8C,      //baby CloudRunner chirp

    SOUND_8E_Magic_Chime = 0x8E,  // used by collectable DLL
    SOUND_8F_Water_Paddle = 0x8F, // used by DFlog

    SOUND_90_Heavier_Whoosh = 0x90,
    SOUND_91_Heavy_Whoosh = 0x91,

    SOUND_95_Explosion = 0x95, //Cannon
    SOUND_96_Cannon = 0x96, //SB_ShipGun
    
    SOUND_99_Punchy_Smack = 0x99,

    SOUND_9B_Transporter_Hiss = 0x9B,

    SOUND_9D_Fire_Loop = 0x9D,          //10 HOURS of Relaxing Fireplace Sounds - Burning Fireplace & Crackling Fire Sounds
    SOUND_9E = 0x9E,

    SOUND_A0_Cmdmenu_Item_Locked = 0xA0, // cmdmenu (spooky sound) - plays if an inventory item can't be used (unused in practice)

    SOUND_A4_Blocked_Attack = 0xA4, 

    SOUND_AB_Death_Chant = 0xAB,        //unused death chant (see hour footage)

    SOUND_AF_Take_Out_Staff = 0xAF,
    SOUND_B0_Put_Back_Staff = 0xB0,

    SOUND_B6_Weapon_Whoosh = 0xB6,
    SOUND_B7_Weapon_Whish = 0xB7,
    SOUND_B8_Weapon_Whiff = 0xB8,

    SOUND_C2_CloudRunner_Chirp_Double = 0xC2,  
    SOUND_C3_CloudRunner_Chirp = 0xC3,  
    SOUND_C4_CloudRunner_Chirp_Descending = 0xC4,  
    SOUND_C5_CloudRunner_Chirp_Warble = 0xC5,  

    SOUND_D6_Krystal_Hup = 0xD6,           //player attack sfx
    SOUND_D7_Krystal_Hut = 0xD7,           //player attack sfx
    SOUND_D8_Krystal_Huh = 0xD8,           //player attack sfx
    SOUND_D9_Krystal_Hurt_Agh = 0xD9,      //player hurt sfx
    SOUND_DA_Krystal_Hurt_Ough = 0xDA,     //player hurt sfx
    SOUND_DB_Krystal_Hurt_Ack = 0xDB,      //player hurt sfx
    SOUND_DC_Krystal_Hurt_Ogh = 0xDC,      //player hurt sfx
    SOUND_DD_Krystal_Hurt_Augh = 0xDD,     //player hurt sfx
    SOUND_DE_Krystal_Hurt_Ugh = 0xDE,      //player hurt sfx 
    SOUND_DF_Krystal_Hah = 0xDF,           //player sfx 
    SOUND_E0_Krystal_Hoo = 0xE0,           //player sfx 
    SOUND_E1_Krystal_Ugh = 0xE1,           //SCtotemstrength
    SOUND_E2_Krystal_Yuh = 0xE2,
    SOUND_E3_Krystal_Yaahh = 0xE3,
    SOUND_E4_Krystal_Yeah = 0xE4,
    SOUND_E5_Krystal_Huh = 0xE5,
    SOUND_E6_Krystal_Yah = 0xE6,
    SOUND_E7_Krystal_Hyeh = 0xE7,          //SCtotemstrength
    SOUND_E8_Explosion = 0xE8,
    SOUND_E9_Krystal_Heel = 0xE9,          //"*whistle* Come here!"
    SOUND_EA_Krystal_Find = 0xEA,          //"Seek it out!"
    SOUND_EB_Krystal_Flame = 0xEB,         //"Fight!"
    SOUND_EC_Krystal_Distract = 0xEC,      //"Distract them!"
    SOUND_ED_Krystal_Guard = 0xED,         //"Look after it."
    SOUND_EE_Krystal_Fetch = 0xEE,         //"Go play!"
    SOUND_EF_Sabre_Heel = 0xEF,            //"*whistle* Here boy!"
    SOUND_F0_Krystal_Hurt_Uuugh = 0xF0,    //player hurt sfx 
    SOUND_F1_Sabre_Heel = 0xF1,            //"Seek it out!"
    SOUND_F2_Garbled_Message = 0xF2,    //(sped up)I'veHadAGarbledMessageFromTheWizardSomethingAboutAFloatingMountainHiddenWithinAStorm
    SOUND_F3_Sabre_Distract = 0xF3,        //"Distract 'em!"
    SOUND_F4_Sabre_Guard = 0xF4,           //"Look after it!"
    SOUND_F5_Krystal_Faint = 0xF5,         //player hurt sfx 
    SOUND_F6_SH_Queen_EarthWalker_Saved_2 = 0xF6, //"Thank you for saving my son, and for saving me."
    SOUND_F7_Flap_Heavy = 0xF7,
    SOUND_F8_Flap_Quiet = 0xF8,
    SOUND_F9_Flap = 0xF9,
    SOUND_FA_Low_Crunch = 0xFA,
   
    SOUND_10A_Galleon_Roar = 0x10A,

    SOUND_111_Heavy_Collision = 0x111, //DIMboulder
    SOUND_112_RobotPatrol_Activate = 0x112,

    SOUND_115_Robot_LaserFire = 0x115,

    SOUND_117_Brawl = 0x117,
    SOUND_118_Cartoon_Fling = 0x118,

    SOUND_124 = 0x124,
    SOUND_125_Metal_Clunk = 0x125,

    SOUND_12C_Metal_Unclunk = 0x12C,

    SOUND_129_SnowHorn_Yawn_1 = 0x129,
    SOUND_12A_SnowHorn_SnoreHorn = 0x12A,
    SOUND_12B_SnowHorn_Yawn_2 = 0x12B,

    SOUND_12D = 0x12D,
    SOUND_12E = 0x12E,
    SOUND_12F = 0x12F,

    SOUND_130 = 0x130,
    SOUND_131 = 0x131, // RobotPatrol "yipee :)"

    SOUND_135_Laser_Hum = 0x135,

    SOUND_140_Galleon_Propeller_Loop = 0x140,

    SOUND_142_Krystal_Play = 0x142,          //"Go play!"
    SOUND_143_Krystal_Fetch = 0x143,         //"Fetch!"
    SOUND_144_Krystal_Chase = 0x144,         //"Chase!" (Scrapped recreational sidekick commands?)
    SOUND_145_Krystal_Hide_and_Seek = 0x145, //"Hide and Seek!"
    SOUND_146_Krystal_Tag = 0x146,           //"Tag."
    SOUND_147_Krystal_Tug_of_War = 0x147,    //"Tug o' War!"
    SOUND_148_Krystal_Rodeo = 0x148,         //"Rodeo!"
    SOUND_149_Sabre_Fetch = 0x149,           //"Fetch!"
    SOUND_14A_Sabre_Chase = 0x14A,           //"Chase!"
    SOUND_14B_Sabre_Hide_and_Seek = 0x14B,   //"Hide and Seek!"
    SOUND_14C_Sabre_Tag = 0x14C,             //"Tag!"
    SOUND_14D_Sabre_Tug_of_War = 0x14D,      //"Tug of War!"
    SOUND_14E_Sabre_Rodeo = 0x14E,           //"Rodeo!"

    SOUND_153_SharpClaw_Here_Fishy = 0x153, //"Heeere fishy! *laughs*"
    SOUND_154_SharpClaw_Here_Fishy_Fishy = 0x154,   //"Heeere fishy-fishy! *laughs*"
    SOUND_155_Tricky_Hey_Look_at_This = 0x155,      //(Heard along the path to the SnowHorn geyser area in the One Hour Footage)
    SOUND_156_Tricky_Wait_Theres_Something_Close_By = 0x156, //(Heard along the path to the SnowHorn geyser area in the One Hour Footage)
    SOUND_157_Bird_Call_Warbling = 0x157, //NWsfx
    SOUND_158_Bird_Call_Whistle_Descending = 0x158, //NWsfx

    SOUND_15A_Bird_Call_Whistle_Ascending = 0x15A, //NWsfx
    SOUND_15B_Bird_Call_Squawk = 0x15B, //NWsfx

    SOUND_160_Toy_Squeak = 0x160, //Unused?
    SOUND_161_Toy_Squeak = 0x161,
    
    SOUND_163_Toy_Double_Squeak = 0x163, //Unused?

    SOUND_169_SharpClaw_Taunt_1 = 0x169, //"Hey you! *snort* C'mon and fight! *snort*"
    SOUND_16A_SharpClaw_Taunt_2 = 0x16A, //"C'mon! *snort* Are you chicken? Hrgh."
    SOUND_16B_SharpClaw_Taunt_3 = 0x16B, //"C'mooon! Press Z to fight."

    SOUND_174_Machinery_Move_A = 0x174, //SB_ShipGun
    SOUND_175_Machinery_Move_B = 0x175, //SB_ShipGun
    SOUND_176_Explosion_A = 0x176, //SB_ShipGun
    SOUND_177_Explosion_B = 0x177, //SB_ShipGun

    SOUND_179_Galleon_Roar = 0x179,
    SOUND_17A_Galleon_Roar = 0x17A,
    SOUND_17B_Galleon_Rumble_Loop = 0x17B,

    SOUND_183_Sabre_Freezing_A = 0x183,     //"I'm freezing!"
    SOUND_184_Sabre_Exit_Icy_Water = 0x184, //"That's much better!"

    SOUND_193_Sabre_Freezing_B = 0x193,     //"That's too cold for me!"
    SOUND_194_Metal_Clunk = 0x194,

    SOUND_197_Cartoon_Fling = 0x197,

    SOUND_19A_Magic_Reverse_Cymbal = 0x19A, //SpellOverlay
    
    SOUND_1C9_SharpClaw_Snore_Loop = 0x1C9,

    SOUND_1CF_CRF_Uncle_Help_Me = 0x1CF, //"Help me!" (UNUSED)
    SOUND_1D0_CRF_Uncle_Get_Me_Out = 0x1D0, //"Get me out of here!"
    SOUND_1D1 = 0x1D1, //Silent

    SOUND_1D2_Roar = 0x1D2, // Deleted genprops object
    SOUND_1D3_Fire_Crackling_Loop = 0x1D3,
    SOUND_1D4_Metal_Ratcheting_Loop = 0x1D4,
    SOUND_1D5_Metal_Squeak = 0x1D5,

    SOUND_1E1_Stone_Moving_Loop = 0x1E1,

    SOUND_1E2_Garunda_Te_Will_somebody_get_me_out_of_here = 0x1E2,
    SOUND_1E3_SharpClaw_Ah_Shuddup = 0x1E3, // used in DLL 33

    SOUND_1EB_Wooden_Partition_Sliding = 0x1EB, // used when WM transporter room door moves

    SOUND_1FB_EarthWalker_Help = 0x1FB,

    SOUND_222_NW_Tricky_Sharpclaw_Help = 0x222,

    SOUND_226_Fall_Impact = 0x226,
    SOUND_227_Thud = 0x227,
    SOUND_228_Laser_Zap = 0x228,

    SOUND_236_SharpClaw_Argh = 0x236, //DR_NiceSharpy
    SOUND_237_SharpClaw_Arghhh = 0x237,
    SOUND_238_SharpClaw_Snort = 0x238,
    SOUND_239_SharpClaw_Rah_Snort = 0x239, //DR_NiceSharpy
    SOUND_23A_SharpClaw_Ugh_Snort = 0x23A,
    SOUND_23B_SharpClaw_Hyah = 0x23B,
    SOUND_23C_SharpClaw_Ryah = 0x23C,
    SOUND_23D_SharpClaw_Hhhhah = 0x23D,
    SOUND_23E_SharpClaw_Rrrgh = 0x23E,
    SOUND_23F_SharpClaw_Nyeh_Nyah = 0x23F,
    SOUND_240_SharpClaw_Snort = 0x240,

    SOUND_242_Failure_Glissando = 0x242,

    SOUND_25B_Magic_Attack_Deflected = 0x25B,
    SOUND_25C_Melee_Attack_Deflected = 0x25C,

    SOUND_25F_SB_CloudRunner_battle_tips_1 = 0x25F,
    SOUND_260_SB_CloudRunner_battle_tips_2 = 0x260,
    SOUND_261_SB_CloudRunner_battle_tips_3 = 0x261,

    SOUND_277_Galleon_Creaking = 0x277,

    SOUND_27A_Wood_Creak_A = 0x27A,
    SOUND_27B_Wood_Creak_B = 0x27B,
    SOUND_27C_Footstep_Wood = 0x27C, //Creaky old wood [FOOTSTEP FOLEY]
    SOUND_27D_Footstep_Wood = 0x27D, //Creaky old wood [FOOTSTEP FOLEY]
    SOUND_27E_Footstep_Wood = 0x27E, //Creaky old wood [FOOTSTEP FOLEY]
    SOUND_27F_Footstep_Wood = 0x27F, //Creaky old wood [FOOTSTEP FOLEY]

    SOUND_280_Footstep_Stone = 0x280, //Solid terrain [FOOTSTEP FOLEY]
    SOUND_281_Footstep_Stone = 0x281, //Solid terrain [FOOTSTEP FOLEY]
    SOUND_282_Footstep_Stone_Hard = 0x282, //Solid terrain [FOOTSTEP FOLEY]
    SOUND_283_Footstep_Stone_Hard = 0x283, //Solid terrain [FOOTSTEP FOLEY]

    SOUND_284_SB_Kyte_Heeelp = 0x284,
    SOUND_285_SB_Kyte_Find_the_wizard_and_get_me_out_of_here = 0x285,
    SOUND_286 = 0x286, //Krazoa text
    SOUND_287_SB_Kyte_Empty = 0x287,

    SOUND_289_Engine_Loop = 0x289,
    
    SOUND_28A_Cmdmenu_MoveSelection = 0x28A,
    SOUND_28B_Cmdmenu_Use = 0x28B,
    SOUND_28C_Cmdmenu_Close = 0x28C,
    SOUND_28D_Cmdmenu_OpenBag_HighPitch = 0x28D, // cmdmenu
    SOUND_28E = 0x28E,
    SOUND_28F_Hiss_Loop = 0x28F,
    SOUND_290_Propeller_Loop = 0x290,

    SOUND_292_Impact = 0x292, // used by IMSnowBike

    SOUND_2B8_Spell_Fired = 0x2B8, //used by Projectile Spell and Grenade Spell (and by Ice Beam?)
    
    SOUND_2BB_Laser_Stop_Hiss = 0x2BB,

    SOUND_2F8_Door_Opening = 0x2f8, // used by doors in Krazoa Shrines
    SOUND_2F9_Door_Closing = 0x2f9, // used by doors in Krazoa Shrines

    SOUND_303 = 0x303,
    SOUND_304_Burning_Loop = 0x304, // flame blast

    SOUND_32B_SandWorm_Snarl = 0x32B, //CCsandwormBoss

    SOUND_335_SandWorm_Snarl = 0x335, //CCsandwormBoss
    SOUND_336_Worm_Wounded = 0x336,
    SOUND_337_Worm_Wounded = 0x337,
    SOUND_338_Blast = 0x338,
    SOUND_339_Worm_Emerge = 0x339,
    SOUND_33A_Worm_Roar = 0x33A, //SnowWormSmall
    SOUND_33B_Worm_Dying = 0x33B,
    SOUND_33C_Hiss = 0x33C, //SnowWormSmall
    SOUND_33D_Hiss_Long = 0x33D, //SnowWormSmall
    SOUND_33E_Reverse_Magic_Hiss = 0x33E, //ECSHshrine (when cups rise)
    SOUND_33F_Cup_Slide_Loop = 0x33F, //ECSH_Cup

    SOUND_342_Low_Whoosh = 0x342, // used in DLL 466

    SOUND_343_Eerie_Ringing = 0x343, // ECSH_Cup (when Krazoa Spirit enters it)
    SOUND_344_Chime = 0x344,

    SOUND_357_Magic_Hum_Loop = 0x357,       //DBSH_Symbol
    SOUND_358_Reverse_Static_Hiss = 0x358,  //DBSH_Symbol

    SOUND_35A_Low_Whoosh = 0x35A, // WMrock
    SOUND_35B_Rock_Slide = 0x35B, // WMrock

    SOUND_35D_GuardClaw_Yawn = 0x35D,        //DR_SupGuardClaw
    SOUND_35E_SharpClaw_Staff_Swing = 0x35E, //DR_SupGuardClaw
    SOUND_35F_GuardClaw_Step = 0x35F,        //DR_SupGuardClaw
    SOUND_360_GuardClaw_Step2 = 0x360,
    SOUND_361_GuardClaw_Go_Away = 0x361, //DR_SupGuardClaw
    SOUND_362_GuardClaw_Hah = 0x362,     //DR_SupGuardClaw
    SOUND_363_GuardClaw_Hey_You = 0x363,

    SOUND_365_GuardClaw_Come_Here = 0x365,
    SOUND_366_GuardClaw_Rawr = 0x366,
    SOUND_367_GuardClaw_SharpClaw_Only = 0x367,

    SOUND_368_Footstep_Snow = 0x368, //Creaky snow compacting underfoot [FOOTSTEP FOLEY]
    SOUND_369_Footstep_Snow = 0x369, //Creaky snow compacting underfoot [FOOTSTEP FOLEY]
    SOUND_36A_Footstep_Grit = 0x36A, //Rougher ground [FOOTSTEP FOLEY]
    SOUND_36B_Footstep_Grit = 0x36B, //Rougher ground [FOOTSTEP FOLEY]

    SOUND_36E_Lever_Clunk = 0x36e, // used by many levers (e.g. ones leading to Cape Claw courtyard)

    SOUND_371_Crate_Smash = 0x371,  // used by MediumMetalCrat, SmallBasket
    SOUND_372_Crate_Struck = 0x372, // used by MediumMetalCrat

    SOUND_374_Whack = 0x374,
    SOUND_375_Smack1 = 0x375,
    SOUND_376_Smack2 = 0x376,
    SOUND_377_Metal_Smack = 0x377,
    SOUND_378_Metal_Whack = 0x378,
    SOUND_379_Metal_Slice = 0x379,

    SOUND_37B_Snowy_Crunch = 0x37B,

    SOUND_380_Scorching_Impact = 0x380, //DRbullet

    SOUND_386_Squelched_Impact = 0x386, //DRbullet

    SOUND_387_Wood_Impact = 0x387, //DIMWoodDoor
    SOUND_388_Wood_Smash = 0x388, //DIMWoodDoor
    SOUND_389_Explosion = 0x389, //DIMExplosion

    SOUND_3C4_Conveyor_Loop = 0x3C4, //DIM2Conveyor

    SOUND_3D6 = 0x3D6, // used in SHroot (DLL 510)
    SOUND_3D7_Whoosh = 0x3D7, //used in SHroot (DLL 510), DIM2Icicle (DLL 562) 
    SOUND_3D8_Water_Splash = 0x3D8, // used in pushpull (DLL 274), SHroot (DLL 510), DIM2Icicle (DLL 562)
    
    SOUND_3E3_Ice_Cracking = 0x3E3, //DIM2Icicle

    SOUND_3EC_Water_Wade_Slow_A = 0x3EC,
    SOUND_3ED_Water_Wade_Slow_B = 0x3ED,

    SOUND_402_Footstep_Ice = 0x402, //Creaky ice [FOOTSTEP FOLEY]
    SOUND_403 = 0x403,
    SOUND_404_Footstep_Ice = 0x404, //Creaky ice [FOOTSTEP FOLEY]

    SOUND_406_Footstep_Ice = 0x406, //Creaky ice [FOOTSTEP FOLEY]
    SOUND_407_Footstep_Ice = 0x407, //Creaky ice [FOOTSTEP FOLEY]

    SOUND_411_SharpClaw_Laughing = 0x411, //"Ehhh-hehehehehhh!"

    SOUND_424_Flame_Lighting = 0x424,

    SOUND_43C_Target_Highlighted = 0x43C, // camera DLL [Interaction Arrow]
    SOUND_43D_Transporter_Fire = 0x43D,
    SOUND_43E_Stone_Block_Moving = 0x43e,

    SOUND_482_RopeBaddie_Squawk = 0x482, //RopeBaddie
    SOUND_483_RopeBaddie_Squeak = 0x483, //RopeBaddie
    SOUND_484_RopeBaddie_Roar = 0x484,   //RopeBaddie
    SOUND_485_RopeBaddie_Babble = 0x485, //RopeBaddie
    SOUND_486_RopeBaddie_Cry = 0x486,    //RopeBaddie

    SOUND_WM_Sun_Whoosh = 0x487, //used by WMsun

    SOUND_491 = 0x491,
    SOUND_492 = 0x492,
    SOUND_493 = 0x493,

    SOUND_4B1 = 0x4B1,
    
    SOUND_LightFoot_Shout = 0x4B7,

    SOUND_4B9 = 0x4B9,
    
    SOUND_4BB = 0x4BB,
    SOUND_4BC_Tricky_Dig_EMPTY = 0x4BC, //NWtricky (empty)
    
    SOUND_4D0_SharpClaw_Grunt = 0x4D0, //"Hhhah!"
    SOUND_4D1_SharpClaw_Growl = 0x4D1, //"Grrr..."

    SOUND_506_Chomping_Food = 0x506, //collectable

    SOUND_509_Engine_Boom = 0x509, //IMspacecraft
    SOUND_50a_Fire_Burning_Low_Loop = 0x50a,
    SOUND_50b_Fire_Burning_High_Loop = 0x50b,

    SOUND_50C_Low_Rumble_Loop = 0x50C, //IMSnowBike
    SOUND_50D_Jet_Loop = 0x50D,        //IMSnowBike
    SOUND_50E = 0x50E,                 //IMIcicle
    SOUND_50F = 0x50F,                 //IMIcicle
    SOUND_510_Ice_Shatter = 0x510,                 //IMIcicle

    SOUND_53A_Spore_Spray_Intro = 0x53A, //used by SHkillermushroom
    SOUND_53B_Spore_Spray_Loop = 0x53B, //used by SHkillermushroom
    SOUND_53C_Mushroom_Bounce = 0x53C, //used by SHbluemushroom

    SOUND_53E_Crunch = 0x53E, //WaterBaddie
    SOUND_53F_Water_Paddle = 0x53F, //WaterBaddie
    SOUND_540_Water_Paddle = 0x540, //WaterBaddie
    SOUND_541_WaterBaddie_Squeak = 0x541, //WaterBaddie
    SOUND_542_WaterBaddie_Squeak = 0x542, //WaterBaddie
    SOUND_543_WaterBaddie_Cry = 0x543, //WaterBaddie
    SOUND_544_Wood_Struck = 0x544, //Tumbleweedbush, when struck
 
    SOUND_547_Light_Bump = 0x547, //WaterBaddie

    SOUND_57A = 0x57A, //tesla.c

    SOUND_57C = 0x57C, //tesla.c
    SOUND_57D = 0x57D, //tesla.c
    SOUND_57E = 0x57E, //tesla.c
    
    SOUND_5B4 = 0x5B4,
    SOUND_5B5_Explosion_Debris_Crash = 0x5B5,

    SOUND_5B7 = 0x5B7,
    SOUND_5B8 = 0x5B8,
    SOUND_5B9 = 0x5B9,

    SOUND_5BC_SharpClaw_Laughing = 0x5BC, //"Rahhh-hehehehehhh!"

    SOUND_PICMENU_SELECT = 0x5D3,
    SOUND_PICMENU_BACK = 0x5D4, // Used in DLL 66
    SOUND_PICMENU_MOVE = 0x5D5, // Used in DLL 66
    SOUND_RECAP_MENU_SELECT = 0x5D6, // Gong when starting game

    SOUND_5EA_Cmdmenu_ShowHUD = 0x5EA, // used in DLL 1 cmdmenu
    SOUND_5EB_Magic_Refill_Chime = 0x5EB, // used in DLL 210
    SOUND_5EC_Cmdmenu_OpenBag = 0x5EC, // cmdmenu
    SOUND_5ED_Cmdmenu_OpenSpellBook = 0x5ED, // cmdmenu

    SOUND_5EE_Eating_Food = 0x5EE, //used by DLL 314 foodbag

    SOUND_5F0_Cmdmenu_OpenSidekickMenu = 0x5F0, // cmdmenu

    SOUND_5F6_Tumbleweed_Roll = 0x5F6, // used in DLL 227
    SOUND_5F7_Tumbleweed_Disintegrate = 0x5F7, // used in DLL 227

    SOUND_5FB_Chirp = 0x5FB, //SnowWormSmall
    SOUND_5FC_Triple_Chirp = 0x5FC, //SnowWormSmall
    SOUND_5FD_Trill = 0x5FD, //SnowWormSmall
    SOUND_5FE_Squeak = 0x5FE, //SnowWormSmall
    SOUND_5FF_Cry_Hurt = 0x5FF, //SnowWormSmall
    SOUND_600_Cry_Hurt = 0x600, //SnowWormSmall
    SOUND_601_Worm_Croak = 0x601, //SnowWormSmall
    SOUND_602_Emerge_Snowy = 0x602, //SnowWormSmall
    
    SOUND_612_Lantern_Crackle_Loop = 0x612,  // DF_Lantern
    SOUND_613_Gold_Bounce = 0x613,  // used in SCcollectables
    SOUND_614_Tumbleweed_Squeak_1 = 0x614, // used in DLL 227
    SOUND_615_Tumbleweed_Squeak_2 = 0x615, // used in DLL 227

    SOUND_618_Slice_Impact = 0x618, //magicplant
    SOUND_619_Twinkle_Loop = 0x619, //magicplant
    SOUND_61A_Crystal_Ringing = 0x61A, //magicplant
    SOUND_61B = 0x61B, //DBStealerWorm

    SOUND_633 = 0x633, // empty? used by player DLL
    SOUND_634 = 0x634, // empty? used by SmallBasket
    SOUND_637_Heavy_Whoosh = 0x637,

    SOUND_64C_Wicker_Rattle = 0x64C, // used by MediumCrate, SmallBasket
    SOUND_64D_Wooden_Rattle = 0x64D, // used by MediumCrate, SmallBasket

    SOUND_669_Insect_Scurry_Loop = 0x669, // Scarab
    
    SOUND_66B = 0x66B,

    SOUND_66E_Ting = 0x66E, // MagicDust

    SOUND_677_Metal_Clang = 0x677, // snowhorn related
    SOUND_678 = 0x678,
    SOUND_679 = 0x679,

    SOUND_688_KT_Rex_Stomp = 0x688,
    SOUND_689_KT_Rex_Stomp = 0x689,
    SOUND_68A_KT_Rex_Stomp = 0x68A,
    
    SOUND_68B_KT_Rex_Breathing1 = 0x68B,
    SOUND_68C_KT_Rex_Breathing2 = 0x68C,
    SOUND_68D_KT_Rex_Roar_Kinda = 0x68D,
    SOUND_68E_KT_Rex_Noise = 0x68E, // when he notices sabre?
    SOUND_68F_KT_Rex_Roar = 0x68F,
    SOUND_690_KT_Rex_Roar = 0x690,
    SOUND_691_KT_Rex_Roar = 0x691,

    SOUND_693_Explosion = 0x693, // used by KT_Rex
    SOUND_694_KT_Laserwall_PowerUp = 0x694, // used by KT_Lazerwall
    SOUND_695_KT_Laserwall_Zap = 0x695, // used by KT_Lazerwall
    SOUND_696_KT_Laserwall_PowerDown = 0x696, // used by KT_Lazerwall

    SOUND_699_KT_RaisingFloorSwitches = 0x699,

    SOUND_6AB_Electric_Arcing_Loop = 0x6AB, //played at tiny volume in player DLL?
    SOUND_6AC_Electric_Zap = 0x6AC,
    SOUND_6AD_Electric_Crackle = 0x6AD,

    SOUND_6B4_Basket_Carry = 0x6B4, // used by player
    SOUND_6B5_Crate_Struck = 0x6B5, // used by MediumCrate
    SOUND_6B6_Crate_Smash = 0x6B6,  // used by MediumCrate, SmallBasket
    SOUND_6B7_Crate_Hiss = 0x6B7,   // used by MediumCrate, SmallBasket
    SOUND_6B8_Crate_Hiss = 0x6B8,   // used by SmallBasket
    SOUND_6B9_Crate_Hiss = 0x6B9,   // used by SmallBasket

    SOUND_6BB_Creature_Cry = 0x6BB, // Scarab
    SOUND_6BC_Creature_Cry = 0x6BC, // Duster, Scarab
    SOUND_6BD_Creature_Death_Cry = 0x6BD, // Scarab

    SOUND_6C3 = 0x6C3, // ProjBall

    SOUND_6CA_Chime = 0x6CA, // Duster

    SOUND_6E2 = 0x6E2, // used by KT_RexFloorSwitch

    SOUND_6E4_ScorpionRobot_Activate = 0x6E4,
    SOUND_6E5_ScorpionRobot_Moving = 0x6E5,
    SOUND_6E6_Interaction_Refused = 0x6E6, // camera DLL
    SOUND_6E7_ScorpionRobot_Damaged = 0x6E7,

    SOUND_6E9_Wooden_Ratcheting = 0x6E9,

    SOUND_6EC_Mechanical_Hum_Loop = 0x6EC, // used in DLL 641

    SOUND_6F8_ScorpionRobot_Destroyed = 0x6F8,
    SOUND_6F9_Explosion = 0x6F9, // used by KT_Rex
    SOUND_6FA = 0x6FA, // used by KT_Rex
    SOUND_6FB = 0x6FB, // used by KT_Rex
    SOUND_6FC_KT_Rex_Slam = 0x6FC,
    SOUND_6FD_KT_Rex_Roar = 0x6FD,
    SOUND_6FE_KT_Rex_Roar = 0x6FE,

    SOUND_700_Krystal_Ugh = 0x700,      //player hurt sfx
    SOUND_701_Sabre_Ugh_EMPTY = 0x701,  //NOTE: seems to be empty, but intended as Sabre's counterpart to 0x700

    SOUND_710_Sabre_Test_of_Strength_1 = 0x710, //DBSH_Symbol
    SOUND_711_Sabre_Test_of_Strength_2 = 0x711, //DBSH_Symbol
    SOUND_712_Sabre_Test_of_Strength_3 = 0x712, //DBSH_Symbol

    SOUND_71F = 0x71F,
    SOUND_720 = 0x720,
    SOUND_721 = 0x721,
    SOUND_722_Impact_Wobble = 0x722, //Pollen
    SOUND_723 = 0x723,

    SOUND_72C = 0x72C,
    SOUND_72D_Lock_On = 0x72D,          //Z-targetting
    SOUND_72E_Lock_Disengage = 0x72E,   //Z-targetting

    SOUND_72F_Harsh_Magical_Thrum_Loop = 0x72F, // used in DLL 475 GPSH_flybaddie
    SOUND_730_Electrified_Blast = 0x730, // used in DLL 475 GPSH_flybaddie

    SOUND_744_Mushroom_Hit = 0x744, //used by SHmushroom, SHkillermushroom
    SOUND_745_Mushroom_Stunned_Loop = 0x745, //used by SHmushroom, SHkillermushroom

    SOUND_74B_Garunda_Te_That_tastes_great_Hurry_up_boy = 0x74B,

    SOUND_768_Rope_Climb = 0x768, // used by player DLL
    SOUND_769_Whoosh_Ladder_Slide = 0x769, // used by player DLL

    SOUND_76D_Log_Bump = 0x76D, // used by DFlog, BWlog

    SOUND_76F = 0x76F, //DFturbine

    SOUND_775_Timer_Countdown = 0x775,
    SOUND_776_Wooden_Creaking_Loop = 0x776, //used by SCtotemstrength
    
    SOUND_779_Water_Rushing_Loop = 0x779,  //DFwhirlpool, babbling river-like sound
    SOUND_77A_Water_Draining_Loop = 0x77A, //DFwhirlpool, static-y waterfall-like sound

    SOUND_77C_Capy_Sniff = 0x77C,
    SOUND_77D_Capy_Eat = 0x77D,

    SOUND_780_Hatch_Opening = 0x780,

    SOUND_782 = 0x782, //DFpulley
    SOUND_783_Rope_Strain = 0x783, //DFcradle
    SOUND_784_Rope_Strain = 0x784, //DFcradle
    SOUND_785_Rope_Strain = 0x785, //DFcradle
    SOUND_786_Wooden_Ratcheting_Loop = 0x786, //SC_totempole (when approaching spinning pole)

    SOUND_78C = 0x78C, //DFPLevelControl (empty?)
    
    SOUND_793 = 0x793, //DFPLevelControl (empty?)

    SOUND_796_Pole_Rotate = 0x796,

    SOUND_798_Puzzle_Solved = 0x798, // louder than B89, used when placing MoonSeeds

    SOUND_79C_Cmdmenu_CantUse = 0x79C,

    SOUND_7AE_Switch_Hit_Blast = 0x7AE,
    SOUND_7AF_Switch_Reset_Swoosh = 0x7AF,
    SOUND_7B0 = 0x7B0,
    SOUND_7B1 = 0x7B1,

    SOUND_7F6_Firefly_Twinkle_Loop = 0x7F6,

    SOUND_809_Mechanical_Ratcheting_Loop = 0x809,

    SOUND_80B_Crackling_Freezing = 0x80B,
    SOUND_80C_Steam_Hissing = 0x80C,

    SOUND_814_Cmdmenu_OpenSubMenu = 0x814,

    SOUND_837 = 0x837,
    
    SOUND_83F = 0x83F, 
    
    SOUND_840 = 0x840, 
    SOUND_841 = 0x841,
    SOUND_842 = 0x842,

    SOUND_849 = 0x849, 
    SOUND_84A = 0x84A,
    SOUND_84B = 0x84B,
    
    SOUND_850 = 0x850,
    SOUND_851_Laser_Blast = 0x851, // DRbullet

    SOUND_855 = 0x855,
    SOUND_856 = 0x856,
    SOUND_857 = 0x857,
    SOUND_858_Explosion = 0x858, //CFExplodeFloor/CFExplodeWall/DRSmallExplodeW/DRExplodeWall

    SOUND_860_Explosion_Mid = 0x860, //DRexplodeDoor
    
    SOUND_87B_Ting = 0x87B, // Duster
    
    SOUND_87E_Duster_Cry = 0x87E, // Duster "Hey look at this!!"
    
    SOUND_883_Footstep_Mud_1 = 0x883, //player 
    SOUND_884_Footstep_Mud_2 = 0x884, //player 

    SOUND_88B_Pulley_Operating = 0x88B, 
    
    SOUND_88D_Footstep_Marsh = 0x88D, //Sticky squelchy footstep [FOOTSTEP FOLEY]

    SOUND_899 = 0x899,
    SOUND_89A = 0x89A,
    SOUND_89B = 0x89B,
    
    SOUND_8A0_Deflate_Honk = 0x8A0,             //SHrocketmushroom
    SOUND_8A1_Spore_Launched = 0x8A1,           //SHrocketmushroom
    SOUND_8A2_Spore_Disintegrate = 0x8A2,       //SHspore
    SOUND_8A3_Rocket_Mushroom_Grow = 0x8A3,     //SHrocketmushroom
    
    SOUND_8C7_Explosion_High = 0x8C7, //DRexplodeDoor

    SOUND_8DB_Eerie_Alarm_Loop = 0x8DB,         //DR_tube
    SOUND_8DC_Ominous_Thrumming_Loop = 0x8DC,   //DR_tube
    SOUND_8DD_BoneHead_Grunt1 = 0x8DD,
    SOUND_8DE_BoneHead_Grunt2 = 0x8DE,
    SOUND_8DF_BoneHead_Grunt3 = 0x8DF,
    SOUND_8E0_BoneHead_Grunt4 = 0x8E0,
    SOUND_8E1_BoneHead_Grunt5 = 0x8E1,
    SOUND_8E2 = 0x8E2,

    SOUND_8EA = 0x8EA,
    SOUND_8EB = 0x8EB,

    SOUND_8ED = 0x8ED,

    SOUND_8FC_Egg_Rattle = 0x8FC, //used by meatPickup (Dino Eggs)
    
    SOUND_90F_Muscle_LightFoot_Cry = 0x90F,     //SCtotemstrength
    SOUND_910_Muscle_LightFoot_Scream = 0x910,  //SCtotemstrength
    SOUND_911_Muscle_LightFoot_Oh_No = 0x911,   //SCtotemstrength

    SOUND_912_Object_Refused = 0x912,

    SOUND_927_Harsh_Electric_Loop = 0x927, // DRbullet

    SOUND_95A_Frigid_Air_Loop = 0x95A, //used by Ice Blast Spell
    SOUND_95B = 0x95B,

    SOUND_96B_Magic_Whir = 0x96B, //DFPLevelControl

    SOUND_986_Waterfall_Low_Loop = 0x986,   // used in DLL 6
    SOUND_987_Waterfall_High_Loop = 0x987,  // used in DLL 6

    SOUND_98F = 0x98F,
    SOUND_990 = 0x990,

    SOUND_999_Mechanical_Ratcheting = 0x999,
    SOUND_99A_Mechanical_Ratcheting = 0x99A,
    SOUND_99B_Flame_Extinguish = 0x99B,
    
    SOUND_99E_Flame_Crackling_Loop = 0x99E,
    SOUND_99F_Metal_Hinge_Squeak = 0x99F,

    SOUND_9A0 = 0x9A0,
    SOUND_9A1 = 0x9A1,

    SOUND_9A3_Magic_Reverse_Cymbal = 0x9A3,

    SOUND_9A7 = 0x9A7,

    SOUND_9AA = 0x9AA,
    SOUND_9AB = 0x9AB,
    SOUND_9AC = 0x9AC,
    SOUND_9AD = 0x9AD,
    SOUND_9AE = 0x9AE,

    SOUND_9B1_Flames_Venting = 0x9B1,   // kamerian related
    SOUND_9B2_Fire_Burning = 0x9B2,     // kamerian related

    SOUND_9B4_Flamethrower = 0x9B4,     // kamerian related
    SOUND_9B5_Explosion = 0x9B5,        // kamerian related

    SOUND_9B9_Block_Shifting = 0x9B9,       //WCpushblock
    SOUND_9BA_Thud = 0x9BA,                 //WCpushblock
    SOUND_9BB_Magic_Reverse_Cymbal = 0x9BB, //WCpushblock

    SOUND_9C5_Vanish = 0x9C5,               //WCpushblock
    SOUND_9C6_Appear = 0x9C6,               //WCpushblock
    
    SOUND_9CD = 0x9CD,

    SOUND_9D2_Fire_Roaring_Loop = 0x9D2,

    SOUND_9F5_Steam_Hiss = 0x9F5,

    SOUND_9F9_Laser_Startup_Hiss = 0x9F9,
    SOUND_9FA_Laser_Whir_Loop = 0x9FA,
    SOUND_9FB_Illusory_Wall_Revealed = 0x9FB,

    SOUND_A11_Stone_Crumbling = 0xA11,

    SOUND_A20_Electric_Surge_Quieter = 0xA20,       //DBdustgeezer
    SOUND_A21_Whoosh_Echoey = 0xA21,                //DBdustgeezer
    SOUND_A22_Electric_Surge = 0xA22,               //DBdustgeezer

    SOUND_A28_Blade_Impact = 0xA28, //DBSpike
    SOUND_A29_Wooden_Ratcheting_Loop = 0xA29, //DBSpike
    SOUND_A2A_Heavy_Swing = 0xA2A, //DBSpike

    SOUND_A3E_Vines_Rustle = 0xA3E, //WGbouncyVine
    SOUND_A3F_Boing = 0xA3F, //WGbouncyVine

    SOUND_A44_DB_Water_Loop = 0xA44,
    SOUND_A45_DB_Water_Spray = 0xA45,

    SOUND_A4E_Dinosaur_Grunt = 0xA4E, // used by PointBack
    SOUND_A4F_Dinosaur_Grunt = 0xA4F, // used by PointBack
    SOUND_A50_Dinosaur_Grunt = 0xA50, // used by PointBack

    SOUND_A71_Rattling_1 = 0xA71, // used by MoonSeeds
    SOUND_A72_Rattling_2 = 0xA72, // used by MoonSeeds
    SOUND_A73 = 0xA73, // used by PointBack
    SOUND_A74 = 0xA74, // used by BWlog
    SOUND_A75 = 0xA75, // used by BWlog
    SOUND_A77 = 0xA77, // used by BWlog
    SOUND_A78_Water_Paddle = 0xA78,

    SOUND_A83_Lunaimar_Grunt = 0xA83,  //Lunaimar

    SOUND_AA4_Hock_Up = 0xAA4,         //Lunaimar
    SOUND_AA5_Heavy_Thwack = 0xAA5,    //Lunaimar

    SOUND_AAE = 0xAAE, // VFP_lavastar sound (Empty)

    SOUND_AB4_Magic_Barrier_Deflect = 0xAB4, //Lunaimar

    SOUND_AC5_Steam_Venting_Hiss_Low = 0xAC5, 
    SOUND_AC6_Steam_Venting_Hiss_High = 0xAC6, 
    
    SOUND_AC8_Ground_Impact = 0xAC8, // used by PointBack
    SOUND_AC9_Impact_Crumbling = 0xAC9, // used by PointBack

    SOUND_AE0 = 0xAE0,
    SOUND_AE1 = 0xAE1,
    SOUND_AE2 = 0xAE2,
    SOUND_AE3 = 0xAE3,
    SOUND_AE4 = 0xAE4,

    SOUND_AFF_Gas_Disperse_Burst = 0xAFF, //Pollen
    
    SOUND_B01_Success_Chime = 0xB01, //NWtreebridge (via seq 0x92)
    SOUND_B02_Gas_Disperse_Burst = 0xB02, //PollenFragment
    SOUND_B03_Acid_Hiss_Loop = 0xB03,     //PollenFragment

    SOUND_B06 = 0xB06,
    SOUND_B07 = 0xB07,

    SOUND_B16 = 0xB16,
    SOUND_B17 = 0xB17,
    SOUND_B18 = 0xB18,
    SOUND_B19 = 0xB19,

    SOUND_B1C_Ladder_Climb_A = 0xB1C,
    SOUND_B1D_Ladder_Climb_B = 0xB1D,

    SOUND_B1E_Climb_Sound_B = 0xB1E,
    SOUND_B1F_Slow_Magic_Chimes = 0xB1F,    //Lunaimar, Balloon Baddie (respawn?)
    SOUND_B20_Low_Grunt = 0xB20,            //Lunaimar, Balloon Baddie (respawn?)
    SOUND_B21_Dissipating_Hiss = 0xB21,     //Lunaimar, Balloon Baddie 
    SOUND_B22_Climb_Sound_A = 0xB22,
    SOUND_B23_Teeth_Chattering = 0xB23, //rarely heard when leaving icy water?
    
    SOUND_B2A_Magic_Gliss_Small = 0xB2A, //MagicDust (when collected)
    SOUND_B2B_Magic_Chime = 0xB2B, //MagicDust (when vanishing)

    SOUND_B31_Item_Collection_Chime = 0xB31,

    SOUND_B38 = 0xB38,
    
    SOUND_B3C_Machinery_Charge_Up = 0xB3C,

    SOUND_B47 = 0xB47,

    SOUND_B55 = 0xB55,

    SOUND_B5C_Machinery_Clunk = 0xB5C,

    SOUND_B62 = 0xB62, // ProjBall
    SOUND_B63 = 0xB63,
    SOUND_B64 = 0xB64,

    SOUND_B6B_Magic_Gliss_Mid = 0xB6B, //MagicDust (when collected)
    SOUND_B6C_Magic_Gliss_Large = 0xB6C, //MagicDust (when collected)
    SOUND_B6D_Magic_Gliss_Huge = 0xB6D, //MagicDust (when collected)
    SOUND_B6E_Green_Scarab_Collected = 0xB6E,
    SOUND_B6F_Red_Scarab_Collected = 0xB6F,
    SOUND_B70_Gold_Scarab_Collected = 0xB70,
    SOUND_B71_Rainbow_Scarab_Collected = 0xB71,
    SOUND_B72_Game_Saved = 0xB72,
    SOUND_B73_Option_Selected = 0xB73,
    SOUND_B74_Gentle_Magic_Loop = 0xB74,
    SOUND_B75_Water_Splash_Big = 0xB75, //Used by Balloon Baddie??

    SOUND_B83 = 0xB83, //used by swarm_baddie

    SOUND_B89_Puzzle_Solved = 0xB89, // "puzzle complete" jingle

    SOUND_B95_Gasvent_Uncovered = 0xB95,
    SOUND_B96_Gasvent_Covered = 0xB96,

    SOUND_BA1_MagicDust_Twinkle = 0xBA1, //MagicDust

    SOUND_BA3_Burning_Loop = 0xBA3,
    SOUND_BA4_Spell_Aim_Hum_Loop = 0xBA4,

    SOUND_BA8_Randorn_Calling_Krystal_1 = 0xBA8,
    SOUND_BA8_Randorn_Calling_Krystal_2 = 0xBA9,
    SOUND_BA8_Randorn_Calling_Krystal_3 = 0xBAA,

    NO_SOUND = -1
};

#define MAX_VOLUME 0x7F
#define MAX_VOLUME_F 127.0f
#define HALF_VOLUME 0x3F

#define PAN_CENTRE 0x40

DLL_INTERFACE(DLL_6_AMSFX) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*Func338)(void);
/*1*/ void (*Func480)(Object *obj);
// Play sound using source object for panning and distance falloff
/*2*/ u32 (*Play)(Object* obj, u16 soundID, u8 volume, u32* soundHandle, char *filename, s32 lineNo, char *code);
/*3*/ void (*Func7E4)(u8 arg0);
/*4*/ void (*SetVol)(u32 soundHandle, u8 volume); //adjust volume
/*5*/ void (*SetPitch)(u32 soundHandle, f32 pitch); //adjust pitch
/*6*/ void (*Stop)(u32 soundHandle);
/*7*/ void (*StopObject)(Object *obj);
/*8*/ s32 (*IsPlaying)(u32 soundHandle);
/*9*/ s32 (*FindEmittersInRange)(Object* listener, s32 distance, s32 minVolume, Object **foundObjs, s32 foundObjsMax);
/*10*/ s32 (*FuncDCC)(s32 arg0, UNK_TYPE_32 arg1, s32* arg2, s32* arg3);
/*11*/ s32 (*GetDefault)(u16 soundID, SoundDef* soundDef);
/*12*/ s32 (*FlushCache)(s32 arg0, UNK_TYPE_32 arg1);
/*13*/ void (*SndPlayEx)(Object* obj, u16 soundID, u32* soundHandle, char *filename, s32 lineNo);
/*14*/ void (*Play2)(Object* obj, u16 soundID, u32* soundHandle);
/*15*/ void (*Play3)(Object* obj, u16 soundID, u8 volume, u32* soundHandle);
/*16*/ void (*FreeObject)(Object *obj);
/*17*/ void (*UpdateDoppler)(s32 soundHandle, Object* emitter, Object* listener, f32 arg3);
/*18*/ void (*WaterFallsControl)(void);
/*19*/ void (*WaterFallsSetFlags)(u8 flags);
/*20*/ void (*PlayCustom)(Object* obj, u16 soundID, f32 pitch, f32 minDist, f32 maxDist, u32* soundHandle);
};

#define dll_amSfx (gDLL_6_AMSFX->vtbl)

#endif //_DLLS_6_H
