#pragma once

#include <cstdint>

namespace Sapphire::World::Action
{
  // ARR basic attacks from screened 2017-21 FF Logs reports. These are
  // conservative estimates. The logs include mitigation, which cannot
  // be reconstructed reliably for most recipients. See tests/xiv_offline/DungeonDamage.md.
  struct DungeonDuty
  {
    uint16_t territory, level, pack, boss;
  };

  struct DungeonEnemy
  {
    uint16_t territory, baseId, nameId, rank, actionId, perMille;
  };

  // Absolute potency at the original layout level. Zero leaves a role unchanged.
  inline constexpr DungeonDuty dungeonDuties[] =
  {
    { 159, 50,   0, 156 }, // The Wanderer's Palace
    { 160, 50, 184, 238 }, // Pharos Sirius
    { 167, 50, 179, 194 }, // Amdapor Keep
    { 170, 38, 191, 190 }, // Cutter's Cry
    { 171, 44, 152, 172 }, // Dzemael Darkhold
    { 217, 50, 165, 296 }, // Castrum Meridianum
    { 224, 50, 188, 409 }, // The Praetorium
    { 349, 50, 228, 391 }, // Copperbell Mines (Hard)
    { 350, 50, 222, 277 }, // Haukke Manor (Hard)
    { 360, 50, 281, 465 }, // Halatali (Hard)
    { 361, 50, 244, 189 }, // Hullbreaker Isle
    { 362, 50, 208, 359 }, // Brayflox's Longstop (Hard)
    { 363, 50, 252, 242 }, // The Lost City of Amdapor
    { 367, 50, 362, 481 }, // The Sunken Temple of Qarn (Hard)
    { 371, 50,   0, 481 }, // Snowcloak
    { 373, 50, 244, 334 }, // The Tam-Tara Deepcroft (Hard)
    { 387, 50, 283, 318 }, // Sastasha (Hard)
  };

  // Territory, BNpcBase, BNpcName, rank, auto action, relative strength in thousandths.
  inline constexpr DungeonEnemy dungeonEnemies[] =
  {
    // The Wanderer's Palace
    { 159,  884, 1547, 2,  871,  974 }, // tonberry king
    { 159, 1052, 1548, 6,  870, 1419 }, // Keeper of Halidom
    { 159, 1053, 1549, 6,  872,  998 }, // giant bavarois
    // Pharos Sirius
    { 160, 2287, 2265, 2, 1482, 1267 }, // siren
    { 160, 2292, 2261, 6, 1488, 1010 }, // zu
    { 160, 2299, 2259, 6,  870,  939 }, // Symond the Unsinkable
    { 160, 2301, 2256, 3,  872, 1529 }, // zombie sailor
    { 160, 2302, 2252, 3,  872, 1003 }, // bhoot
    { 160, 2304, 2245, 3,  872,  936 }, // Sirius leech
    { 160, 2305, 2249, 3,  872,  998 }, // corrupted slime
    { 160, 2306, 2257, 3,  872,  984 }, // zombie barber
    { 160, 2313, 2246, 3,  870,  947 }, // Sirius pugil
    { 160, 2314, 2247, 3,  870,  905 }, // Sirius uragnite
    { 160, 2315, 2248, 3,  870, 2958 }, // Sirius elbst
    { 160, 2317, 2255, 3,  870,  985 }, // screamer
    { 160, 2328, 2264, 6,  870,  924 }, // Tyrant
    // Amdapor Keep
    { 167, 1484, 1696, 2,  870,  999 }, // Anantaboga
    { 167, 1485, 1697, 3,  870,  961 }, // dark helot
    { 167, 1493, 1681, 3,  870, 1118 }, // lunatic follower
    { 167, 1494, 1681, 3,  872,  964 }, // lunatic follower
    { 167, 1497, 1682, 3, 1461, 1081 }, // brontotaur
    { 167, 1499, 1684, 3,  870,  706 }, // vodoriga sleeper
    { 167, 1500, 1685, 3, 1461,  739 }, // soul collector
    { 167, 1502, 1687, 3,  870, 1108 }, // succubus
    { 167, 1503,   29, 3, 1461, 2236 }, // dullahan
    { 167, 1740, 1688, 3, 1461,  857 }, // recluse hippogryph
    // Cutter's Cry
    { 170, 1334, 1589, 6,  870,  991 }, // giant tunnel worm
    { 170, 1606, 1585, 6,  870, 1192 }, // myrmidon princess
    { 170, 1612, 1590, 2,  870,  992 }, // chimera
    { 170, 1615, 1592, 3,  872,  900 }, // sand bat
    { 170, 1616, 1591, 3,  870,  424 }, // myrmidon sentry
    { 170, 1617, 1593, 3,  870, 1230 }, // quicksand basilisk
    { 170, 1618, 1799, 3,  872, 1156 }, // shrapnel
    { 170, 1619, 1596, 3,  872, 1000 }, // sandstorm
    { 170, 1620, 1597, 3,  870,  829 }, // sandshell
    { 170, 1621, 1595, 3,  870, 1041 }, // canyon condor
    { 170, 1622, 1594, 3,  870, 1214 }, // sabotender desertor
    { 170, 1623, 1599, 3,  872,  904 }, // slipsand
    { 170, 1624, 1598, 3,  870, 1198 }, // schorl doblyn
    { 170, 1625, 1600, 3,  872,  852 }, // spriggan crier
    { 170, 1626, 1601, 3,  872, 1244 }, // arkose golem
    // Dzemael Darkhold
    { 171, 1541, 1397, 1,  870,  470 }, // All-seeing Eye
    { 171, 1544, 1415, 1,  872,  999 }, // Taulurd
    { 171, 1546, 1396, 1,  870, 1522 }, // Batraal
    { 171, 1549, 1657, 3,  870,  882 }, // recluse hippogryph
    { 171, 1552, 1655, 3,  870,  911 }, // alpgrot orobon
    { 171, 1553, 1656, 3,  872,  642 }, // diamond-tooth hedgemole
    { 171, 1554, 1652, 3,  870, 1482 }, // lava drake
    { 171, 1555, 1449, 3,  870,  985 }, // hellsbound warrior
    { 171, 1556, 1653, 3,  872, 1304 }, // bone nix
    // Castrum Meridianum
    { 217, 1438, 2118, 2,  872,  996 }, // Livia sas Junius
    { 217, 1865, 2105, 3,  870,  798 }, // 8th Cohort hoplomachus
    { 217, 1867, 2107, 3,  871,  797 }, // 8th Cohort eques
    { 217, 1868, 2108, 3,  872,  810 }, // 8th Cohort secutor
    { 217, 1870, 2110, 3,  873,  990 }, // 8th Cohort sagittarius
    { 217, 1879,  269, 3,  870, 1782 }, // magitek vanguard
    { 217, 1881, 2114, 3,  870, 1377 }, // 8th Cohort centurion
    { 217, 1883, 2116, 6,  870,  997 }, // magitek vanguard F-1
    { 217, 1884, 2117, 6,  870, 1003 }, // magitek colossus rubricatus
    { 217, 1952, 2106, 3,  870, 1157 }, // 8th Cohort laquearius
    { 217, 1959, 2113, 3,  870,  928 }, // imperial war hound
    { 217, 2249,  297, 3,  870, 2436 }, // magitek colossus
    { 217, 2250, 2121, 3,  870,  988 }, // magitek death claw
    // The Praetorium
    { 224, 1437, 2135, 2,  872, 1156 }, // Nero tol Scaeva
    { 224, 1441, 2136, 2,  870,  745 }, // Gaius van Baelsar
    { 224, 1951, 2123, 3,  870,  750 }, // 1st Cohort hoplomachus
    { 224, 1952, 2124, 3,  870, 1248 }, // 1st Cohort laquearius
    { 224, 1953, 2125, 3,  871,  774 }, // 1st Cohort eques
    { 224, 1954, 2126, 3,  872,  798 }, // 1st Cohort secutor
    { 224, 1956, 2128, 3,  873,  978 }, // 1st Cohort sagittarius
    { 224, 1966, 2089, 3,  870, 1185 }, // magitek vanguard H-1
    { 224, 1967, 2130, 3,  870,  728 }, // 1st Cohort primi ordines
    { 224, 1972, 2134, 6,  870, 1218 }, // Mark II magitek colossus
    { 224, 1974, 2137, 2, 1420,  996 }, // the Ultima Weapon
    { 224, 1975, 2137, 2, 1420,  956 }, // the Ultima Weapon
    { 224, 2252,  297, 3,  870, 1417 }, // magitek colossus
    { 224, 2253, 2121, 3,  870, 1402 }, // magitek death claw
    // Copperbell Mines (Hard)
    { 349, 2332, 2268, 3,  870,  979 }, // hecatoncheir quakequeller
    { 349, 2333, 2269, 3,  870, 2242 }, // hecatoncheir tremorward
    { 349, 2334, 2270, 3,  870,  997 }, // hecatoncheir stonehoarder
    { 349, 2335, 2271, 3,  870, 2483 }, // hecatoncheir skullcrusher
    { 349, 2339, 2275, 3,  870, 1004 }, // chalcopyrite coblyn
    { 349, 2340, 2276, 3,  870,  886 }, // pit hippogryph
    { 349, 2341, 2277, 3,  870,  994 }, // ancient uragnite
    { 349, 2342, 2278, 3,  872, 1001 }, // septic slime
    { 349, 2343, 2279, 3,  872,  941 }, // Copperbell nix
    { 349, 2381, 2285, 6,  872, 1136 }, // Gogmagolem
    { 349, 2382, 2286, 6,  872,  589 }, // Biggy
    { 349, 2386, 2289, 2,  872,  991 }, // Ouranos
    // Haukke Manor (Hard)
    { 350, 2365, 2371, 3,  870,  753 }, // altered Wailer
    { 350, 2366, 2371, 3,  870,  830 }, // altered Wailer
    { 350, 2367, 2333, 3,  870,  590 }, // manor footman
    { 350, 2368, 2334, 3,  870, 1100 }, // manor claviger
    { 350, 2369, 2335, 3,  870, 1214 }, // manor sentry
    { 350, 2373, 2338, 3,  870, 1080 }, // writhing statue
    { 350, 2374, 2339, 3,  872, 1625 }, // manor warden
    { 350, 2413, 2340, 3,  870,  764 }, // manor butler
    { 350, 2416, 2342, 3,  870,  882 }, // taurus minion
    { 350, 2419, 2346, 2,  870, 1001 }, // Halicarnassus
    { 350, 2421,  633, 3,  870, 1007 }, // manor maidservant
    // Halatali (Hard)
    { 360, 2718, 2594, 3,  870, 1055 }, // champion gladiator
    { 360, 2719, 2596, 3,  870, 1008 }, // champion marauder
    { 360, 2720, 2595, 3,  870, 1065 }, // champion lancer
    { 360, 2757, 2597, 6,  870,  999 }, // Pyracmon
    { 360, 2761, 2598, 6,  870, 1002 }, // catoblepas
    { 360, 2816, 2584, 3,  872,  914 }, // Halatali bat
    { 360, 2817, 2585, 3,  870,  945 }, // pit wolf
    { 360, 2818, 2750, 3,  870, 1001 }, // pit coeurl pup
    { 360, 2819, 2593, 3,  870, 1084 }, // gold bear
    { 360, 2820, 2586, 3,  870, 1016 }, // pit basilisk
    { 360, 2821, 2587, 3,  872,  929 }, // Coliseum lemur
    { 360, 2822, 2588, 3,  870,  928 }, // fighting vulture
    { 360, 2934, 2592, 3,  870, 1015 }, // pit coeurl
    { 360, 2935, 2751, 3,  870, 1058 }, // pit torama
    { 360, 2936, 2754, 3,  873,  924 }, // champion archer
    // Hullbreaker Isle
    { 361, 2963, 2896, 3,  870,  999 }, // treasure coffer
    { 361, 2994, 2903, 6,  870, 1002 }, // Sjoorm
    // Brayflox's Longstop (Hard)
    { 362, 2775, 2660, 3,  870,  906 }, // Illuminati soldier
    { 362, 2776, 2659, 3,  870, 1190 }, // eoraptor
    { 362, 2777, 1289, 3,  871, 1000 }, // painted colibri
    { 362, 2779, 1288, 3,  872, 1203 }, // raveled raincatcher
    { 362, 2780, 1287, 3,  873,  957 }, // gully galago
    { 362, 2784, 2656, 3,  870,  808 }, // Illuminati glider
    { 362, 2785, 1297, 3,  870, 1196 }, // deep jungle coeurl
    { 362, 2786, 2658, 3,  870, 1353 }, // deep jungle torama
    { 362, 2787, 2662, 3,  870,  968 }, // Illuminati footman
    { 362, 2788, 2663, 3,  871,  927 }, // gobbie beak
    { 362, 2791, 2548, 6,  870,  998 }, // Illuminati commander
    { 362, 2793, 2549, 6,  872,  889 }, // magitek vangob G-III
    { 362, 2796, 2547, 2, 1930, 1135 }, // gobmachine G-VI
    // The Lost City of Amdapor
    { 363, 2684, 2564, 2, 1882, 1417 }, // Diabolos
    { 363, 2688, 2556, 6,  870,  993 }, // decaying gourmand
    { 363, 2701, 2560, 6,  870,  800 }, // Arioch
    { 363, 2705, 2572, 3,  870,  873 }, // gremlin
    { 363, 2706, 2573, 3,  870, 1300 }, // baalzephon
    { 363, 2707, 2574, 3,  872,  602 }, // hecteyes
    { 363, 2708, 2575, 3,  872, 1033 }, // ruins dross
    { 363, 2709, 2576, 3,  872, 1126 }, // demonstool
    { 363, 2710, 2577, 3,  870, 1072 }, // madmite
    { 363, 2712, 2579, 3,  872,  719 }, // wamoura
    { 363, 2713, 2580, 3,  872,  749 }, // wamouracampa
    { 363, 2714, 2581, 3, 1461, 1167 }, // allotaur
    { 363, 2717, 2566, 3, 1461, 1267 }, // mimic
    // The Sunken Temple of Qarn (Hard)
    { 367, 3242, 3050, 3,  870, 1001 }, // Belah'dian knight
    { 367, 3243, 3051, 3,  872, 1054 }, // temple mummy
    { 367, 3244, 3052, 3,  872, 1032 }, // cracked Qarn facer
    { 367, 3245, 3053, 3,  872,  957 }, // temple fox
    { 367, 3246, 3054, 3,  870, 1002 }, // temple mite
    { 367, 3247, 3055, 3,  870,  990 }, // desert viper
    { 367, 3250, 3056, 3,  873,  963 }, // traveled tomb raider
    { 367, 3251, 3057, 3,  870,  958 }, // reckless tomb raider
    { 367, 3252, 3058, 3,  872, 1112 }, // Qarn guardian
    { 367, 3253, 3059, 3,  870, 1002 }, // camptotaur
    { 367, 3254, 3060, 3,  870, 1000 }, // death sickle
    { 367, 3284, 3065, 6,  872, 1000 }, // damaged adjudicator
    { 367, 3348, 3071, 6,  872,  988 }, // sabotender emperatriz
    { 367, 3349, 3075, 6,  870, 1017 }, // vicegerent to the Warden
    // Snowcloak
    { 371, 3335, 3038, 2,  872, 1059 }, // Wandil
    { 371, 3342, 3044, 2,  872,  999 }, // Fenrir
    // The Tam-Tara Deepcroft (Hard)
    { 373, 3050, 2852, 6,  873,  985 }, // Liavinne
    { 373, 3053, 2855, 6, 1461,  875 }, // spare body
    { 373, 3059, 2860, 2,  872, 1058 }, // Avere Bravearm
    { 373, 3079, 2834, 3,  870,  970 }, // Tam-Tara miteling
    { 373, 3080, 2836, 3,  870,  969 }, // Tam-Tara diremite
    { 373, 3081, 2835, 3,  870, 1660 }, // Tam-Tara banemite
    { 373, 3082, 2837, 3,  870,  988 }, // demon pawn
    { 373, 3087, 2842, 3,  872,  793 }, // spare lung
    { 373, 3088, 2843, 3,  872, 1416 }, // discarded eye
    { 373, 3089, 2844, 3,  878, 1013 }, // demonswake
    { 373, 3090, 2845, 3, 1461, 1768 }, // discarded body
    { 373, 3091, 2846, 3,  870, 1376 }, // Dantalion
    { 373, 3092, 2847, 3,  870,  479 }, // phantom knight
    { 373, 3093, 2848, 3,  872,  802 }, // phantom soldier
    { 373, 3095, 2850, 3,  872,  480 }, // flyblown failure
    { 373, 3126, 2914, 3,  870, 1356 }, // gargoyle usher
    { 373, 3127, 2915, 3,  870,  976 }, // vodoriga usher
    // Sastasha (Hard)
    { 387, 3258, 3014, 6,  872, 1013 }, // Karlabos
    { 387, 3259, 3015, 6,  870,  987 }, // Captain Madison
    { 387, 3267, 2997, 3,  870,  979 }, // dripping sallet
    { 387, 3268, 2998, 3,  872,  976 }, // spelaean slug
    { 387, 3269, 2999, 3,  870, 1041 }, // Sastasha pugil
    { 387, 3270, 3000, 3,  870,  990 }, // drowned deckhand
    { 387, 3271, 3001, 3,  873, 1005 }, // drowned topman
    { 387, 3272, 3002, 3,  872, 1006 }, // drowned steersman
    { 387, 3273, 3003, 3,  870,  965 }, // drowned lodesman
    { 387, 3274, 3004, 3,  872,  881 }, // drowned powder monkey
    { 387, 3275, 3005, 3,  872, 1141 }, // drowned boatswain
    { 387, 3277, 3007, 3,  870,  992 }, // beryl crab
    { 387, 3278, 3008, 3,  870, 1047 }, // cave crab
    { 387, 3279, 3009, 3,  870, 1028 }, // grotto piranu
    { 387, 3282, 3012, 3,  870, 1046 }, // drowned courtesan
    { 387, 3283, 3013, 3,  870, 1011 }, // First Mate Haerstymm
  };
}
