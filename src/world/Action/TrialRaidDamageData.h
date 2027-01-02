#pragma once

#include <cstdint>

namespace Sapphire::World::Action
{
  // See tests/xiv_offline/TrialRaidDamage.md. Blank input is reserved for verified missing hits.
  struct TrialRaidHit
  {
    uint16_t territory, baseId, nameId, level, rank, actionId, expected, potency;
  };

  inline constexpr TrialRaidHit trialRaidHits[] = {
    // Horde dragonfly
    { 143, 387, 3323, 50, 0, 7, 110, 81 }, // Attack (observed/3.3)
    { 143, 387, 3323, 50, 0, 3463, 105, 162 }, // Lunge (estimate)
    // Horde aevis
    { 143, 398, 3326, 50, 0, 7, 110, 147 }, // Attack (observed/3.3)
    { 143, 398, 3326, 50, 0, 3455, 115, 178 }, // Swinge (estimate)
    // Vishap
    { 143, 3304, 3330, 50, 2, 7, 110, 415 }, // Attack (estimate)
    { 143, 3304, 3330, 50, 2, 3455, 165, 622 }, // Swinge (estimate)
    { 143, 3304, 3330, 50, 2, 3456, 190, 717 }, // Hard Stomp (estimate)
    { 143, 3304, 3330, 50, 2, 3461, 200, 755 }, // Dragon Breath (estimate)
    // Horde wyvern
    { 143, 3659, 3321, 50, 0, 7, 110, 176 }, // Attack (observed/3.3)
    { 143, 3659, 3321, 50, 0, 3461, 150, 240 }, // Dragon Breath (estimate)
    // bone dragon
    { 174, 2347, 706, 50, 0, 7, 110, 430 }, // Attack (observed/3.3)
    { 174, 2347, 706, 50, 0, 735, 0, 915 }, // Miasma Breath (observed/3.3)
    { 174, 2347, 706, 50, 0, 736, 0, 232 }, // Dark Wave (observed/3.3)
    { 174, 2347, 706, 50, 0, 745, 0, 553 }, // Dark Thorn (observed/3.3)
    { 174, 2347, 706, 50, 0, 1461, 110, 430 }, // attack (observed/3.3)
    // platinal
    { 174, 2349, 707, 50, 0, 7, 110, 657 }, // Attack (observed/later)
    { 174, 2349, 707, 50, 0, 1461, 110, 657 }, // attack (observed/later)
    // Thanatos
    { 174, 2350, 710, 50, 0, 7, 110, 667 }, // Attack (observed/3.3)
    { 174, 2350, 710, 50, 0, 758, 0, 1055 }, // Black Cloud (observed/3.3)
    { 174, 2350, 710, 50, 0, 759, 0, 317 }, // Blighted Gloom (observed/3.3)
    { 174, 2350, 710, 50, 0, 762, 0, 1399 }, // Crepuscule Blade (observed/3.3)
    { 174, 2350, 710, 50, 0, 1461, 110, 667 }, // attack (observed/3.3)
    // nemesis
    { 174, 2352, 711, 50, 0, 7, 110, 400 }, // Attack (observed/3.3)
    { 174, 2352, 711, 50, 0, 1461, 110, 400 }, // attack (observed/3.3)
    // king behemoth
    { 174, 2354, 727, 50, 0, 7, 110, 761 }, // Attack (observed/3.3)
    { 174, 2354, 727, 50, 0, 1461, 110, 761 }, // attack (observed/3.3)
    { 174, 2354, 727, 50, 0, 1750, 0, 773 }, // Thunderbolt (observed/3.3)
    { 174, 2354, 727, 50, 0, 1753, 0, 1358 }, // Wild Horn (observed/3.3)
    // iron giant
    { 174, 2357, 730, 50, 0, 7, 110, 519 }, // Attack (observed/later)
    { 174, 2357, 730, 50, 0, 1461, 110, 519 }, // attack (observed/later)
    // Phlegethon
    { 174, 2360, 732, 50, 0, 7, 110, 1131 }, // Attack (observed/3.3)
    { 174, 2360, 732, 50, 0, 1461, 110, 1131 }, // attack (observed/3.3)
    { 174, 2360, 732, 50, 0, 1725, 0, 1663 }, // Great Divide (observed/3.3)
    // iron claws
    { 174, 2362, 733, 50, 0, 7, 110, 99 }, // Attack (observed/3.3)
    // valefor
    { 174, 2398, 820, 50, 0, 7, 110, 705 }, // Attack (observed/later)
    { 174, 2398, 820, 50, 0, 1461, 110, 705 }, // attack (observed/later)
    // greater demon
    { 174, 2400, 822, 50, 0, 7, 110, 701 }, // Attack (observed/later)
    { 174, 2400, 822, 50, 0, 1461, 110, 701 }, // attack (observed/later)
    // dira
    { 174, 2401, 1864, 50, 0, 7, 110, 549 }, // Attack (observed/later)
    { 174, 2401, 1864, 50, 0, 1461, 110, 549 }, // attack (observed/later)
    // valefor
    { 174, 2404, 820, 50, 0, 7, 110, 500 }, // Attack (observed/later)
    { 174, 2404, 820, 50, 0, 1461, 110, 500 }, // attack (observed/later)
    // greater demon
    { 174, 2405, 822, 50, 0, 7, 110, 494 }, // Attack (observed/later)
    { 174, 2405, 822, 50, 0, 1461, 110, 494 }, // attack (observed/later)
    // dira
    { 174, 2406, 1864, 50, 0, 7, 110, 514 }, // Attack (observed/later)
    { 174, 2406, 1864, 50, 0, 1461, 110, 514 }, // attack (observed/later)
    // Allagan balloon
    { 174, 2408, 1874, 50, 0, 7, 110, 467 }, // Attack (observed/3.3)
    // vassago
    { 174, 2410, 1876, 50, 0, 7, 110, 397 }, // Attack (observed/3.3)
    { 174, 2410, 1876, 50, 0, 1461, 110, 397 }, // attack (observed/3.3)
    { 174, 2410, 1876, 50, 0, 1772, 0, 846 }, // Grim Cleaver (observed/3.3)
    { 174, 2410, 1876, 50, 0, 1773, 0, 315 }, // Grim Halo (observed/3.3)
    // iron giant
    { 174, 2436, 730, 50, 0, 7, 110, 764 }, // Attack (observed/later)
    { 174, 2436, 730, 50, 0, 1461, 110, 764 }, // attack (observed/later)
    // Ifrit
    { 202, 207, 1185, 20, 0, 7, 110, 359 }, // Attack (observed/later)
    { 202, 207, 1185, 20, 0, 453, 230, 764 }, // Incinerate (observed/later)
    { 202, 207, 1185, 20, 0, 454, 100, 188 }, // Vulcan Burst (observed/later)
    { 202, 207, 1185, 20, 0, 458, 400, 1149 }, // Hellfire (observed/later)
    // Titan
    { 206, 246, 1801, 34, 0, 7, 110, 287 }, // Attack (observed/later)
    { 206, 246, 1801, 34, 0, 641, 140, 712 }, // Rock Buster (observed/later)
    { 206, 246, 1801, 34, 0, 642, 100, 357 }, // Tumult (observed/later)
    { 206, 246, 1801, 34, 0, 650, 185, 1072 }, // Landslide (observed/later)
    { 206, 246, 1801, 34, 0, 651, 280, 1397 }, // Geocrush (falloff/later)
    { 206, 246, 1801, 34, 0, 652, 310, 1256 }, // Earthen Fury (observed/later)
    { 206, 246, 1801, 34, 0, 973, 165, 963 }, // Weight of the Land (mapped/later)
    // Whiskerwall Kupdi Koop
    { 207, 221, 718, 50, 0, 870, 155, 448 }, // attack (observed/3.3)
    { 207, 221, 718, 50, 0, 1613, 94, 376 }, // 100-kuponze Swipe (estimate)
    { 207, 221, 718, 50, 0, 1615, 110, 350 }, // Spinning Mogshield (observed/3.3)
    { 207, 221, 718, 50, 2, 870, 155, 448 }, // attack (observed/3.3)
    { 207, 221, 718, 50, 2, 1613, 94, 376 }, // 100-kuponze Swipe (estimate)
    { 207, 221, 718, 50, 2, 1615, 110, 350 }, // Spinning Mogshield (observed/3.3)
    { 207, 222, 719, 50, 0, 870, 155, 478 }, // attack (observed/3.3)
    { 207, 222, 719, 50, 0, 1613, 94, 953 }, // 100-kuponze Swipe (observed/3.3)
    { 207, 222, 719, 50, 0, 1614, 125, 500 }, // Moogle-Go-Round (estimate)
    { 207, 222, 719, 50, 2, 870, 155, 478 }, // attack (observed/3.3)
    { 207, 222, 719, 50, 2, 1613, 94, 953 }, // 100-kuponze Swipe (observed/3.3)
    { 207, 222, 719, 50, 2, 1614, 125, 500 }, // Moogle-Go-Round (estimate)
    { 207, 223, 720, 50, 0, 1620, 105, 162 }, // Pom Holy (estimate)
    { 207, 223, 720, 50, 2, 1620, 105, 162 }, // Pom Holy (estimate)
    { 207, 224, 721, 50, 0, 1621, 90, 191 }, // Moogle Eye Shot (observed/3.3)
    { 207, 224, 721, 50, 0, 1622, 90, 735 }, // Mograin of Death (observed/3.3)
    { 207, 224, 721, 50, 2, 1621, 90, 191 }, // Moogle Eye Shot (observed/3.3)
    { 207, 224, 721, 50, 2, 1622, 90, 735 }, // Mograin of Death (observed/3.3)
    { 207, 225, 722, 50, 0, 1617, 145, 224 }, // Pom Flare (estimate)
    { 207, 225, 722, 50, 0, 1618, 110, 170 }, // Pom Meteor (estimate)
    { 207, 225, 722, 50, 2, 1617, 145, 224 }, // Pom Flare (estimate)
    { 207, 225, 722, 50, 2, 1618, 110, 170 }, // Pom Meteor (estimate)
    { 207, 227, 724, 50, 0, 1625, 115, 476 }, // Moogle Thrust (observed/3.3)
    { 207, 227, 724, 50, 0, 1626, 93, 144 }, // 1000-kuponze Charge (estimate)
    { 207, 227, 724, 50, 2, 1625, 115, 476 }, // Moogle Thrust (observed/3.3)
    { 207, 227, 724, 50, 2, 1626, 93, 144 }, // 1000-kuponze Charge (estimate)
    { 207, 228, 725, 50, 0, 872, 272, 556 }, // attack (observed/3.3)
    { 207, 228, 725, 50, 0, 1626, 93, 1070 }, // 1000-kuponze Charge (observed/3.3)
    { 207, 228, 725, 50, 0, 1627, 115, 1733 }, // Mog Creation (observed/3.3)
    { 207, 228, 725, 50, 0, 1629, 150, 600 }, // Moogle-Go-Round (estimate)
    { 207, 228, 725, 50, 0, 1631, 180, 1041 }, // Pom Meteor (observed/3.3)
    { 207, 228, 725, 50, 0, 1632, 140, 824 }, // Pom Holy (observed/3.3)
    // Whiskerwall Kupdi Koop
    // Ruffletuft Kupta Kapa
    // Ruffletuft Kupta Kapa
    // Furryfoot Kupli Kipp
    // Furryfoot Kupli Kipp
    // Woolywart Kupqu Kogi
    // Woolywart Kupqu Kogi
    // Pukla Puki the Pomburner
    // Pukla Puki the Pomburner
    // Pukna Pako the Tailturner
    // Pukna Pako the Tailturner
    // Good King Moggle Mog XII
    // Garuda
    { 208, 239, 1644, 44, 0, 7, 110, 356 }, // Attack (observed/3.3)
    { 208, 239, 1644, 44, 0, 656, 115, 430 }, // Friction (observed/3.3)
    { 208, 239, 1644, 44, 0, 657, 136, 761 }, // Downburst (observed/3.3)
    { 208, 239, 1644, 44, 0, 658, 152, 434 }, // Wicked Wheel (observed/3.3)
    { 208, 239, 1644, 44, 0, 659, 175, 566 }, // Slipstream (estimate)
    // Garuda
    { 208, 1570, 1644, 44, 0, 656, 115, 178 }, // Friction (estimate)
    { 208, 1570, 1644, 44, 0, 657, 136, 210 }, // Downburst (estimate)
    { 208, 1570, 1644, 44, 0, 658, 152, 235 }, // Wicked Wheel (estimate)
    { 208, 1570, 1644, 44, 0, 659, 175, 270 }, // Slipstream (estimate)
    // dark matter mantis
    { 241, 1997, 1464, 50, 4, 7, 110, 442 }, // Attack (observed/3.3)
    { 241, 1997, 1464, 50, 4, 870, 110, 442 }, // attack (observed/3.3)
    // dark matter golem
    { 241, 1998, 1461, 50, 4, 7, 110, 1114 }, // Attack (observed/3.3)
    { 241, 1998, 1461, 50, 4, 872, 110, 1114 }, // attack (observed/3.3)
    // dark matter pteroc
    { 241, 2003, 1463, 50, 4, 7, 110, 546 }, // Attack (observed/3.3)
    { 241, 2003, 1463, 50, 4, 872, 110, 546 }, // attack (observed/3.3)
    // dark matter pugil
    { 241, 2004, 1480, 50, 0, 7, 110, 111 }, // Attack (observed/3.3)
    { 241, 2004, 1480, 50, 0, 870, 110, 111 }, // attack (observed/3.3)
    // dark matter coeurl
    { 241, 2005, 1462, 50, 4, 7, 110, 672 }, // Attack (observed/3.3)
    { 241, 2005, 1462, 50, 4, 870, 110, 672 }, // attack (observed/3.3)
    // dark matter pelican
    { 241, 2006, 1465, 50, 4, 7, 110, 455 }, // Attack (observed/3.3)
    { 241, 2006, 1465, 50, 4, 871, 110, 455 }, // attack (observed/3.3)
    // Caduceus
    { 241, 2007, 1466, 50, 2, 7, 110, 1186 }, // Attack (observed/3.3)
    { 241, 2007, 1466, 50, 2, 1208, 0, 3215 }, // Hood Swing (observed/3.3)
    { 241, 2007, 1466, 50, 2, 1210, 0, 498 }, // Regorge (observed/3.3)
    // ADS
    { 241, 2183, 1459, 50, 6, 7, 110, 1900 }, // Attack (observed/later)
    // ADS
    { 242, 2009, 1459, 50, 2, 7, 110, 1543 }, // Attack (observed/3.3)
    { 242, 2009, 1459, 50, 2, 1224, 0, 252 }, // Vacuum Wave (observed/3.3)
    // quarantine node
    { 242, 2010, 1468, 50, 6, 7, 110, 980 }, // Attack (estimate)
    // attack node
    { 242, 2011, 1469, 50, 6, 7, 110, 1094 }, // Attack (observed/3.3)
    // sanitary node
    { 242, 2012, 1470, 50, 6, 7, 110, 946 }, // Attack (observed/3.3)
    { 242, 2012, 1470, 50, 6, 1216, 0, 735 }, // High Voltage (observed/3.3)
    // monitoring node
    { 242, 2013, 1471, 50, 6, 7, 110, 569 }, // Attack (observed/3.3)
    { 242, 2013, 1471, 50, 6, 1224, 0, 175 }, // Vacuum Wave (observed/3.3)
    // defense node
    { 242, 2014, 1472, 50, 6, 7, 110, 1276 }, // Attack (observed/3.3)
    { 242, 2014, 1472, 50, 6, 1216, 0, 884 }, // High Voltage (observed/3.3)
    // disposal node
    { 242, 2015, 1473, 50, 6, 7, 110, 1045 }, // Attack (observed/3.3)
    // ADS
    { 242, 2275, 1459, 50, 0, 1224, 0, 369 }, // Vacuum Wave (observed/later)
    // dark matter mantis
    { 243, 1997, 1464, 50, 4, 7, 110, 357 }, // Attack (observed/3.3)
    { 243, 1997, 1464, 50, 4, 870, 110, 357 }, // attack (observed/3.3)
    // dark matter golem
    { 243, 1998, 1461, 50, 4, 7, 110, 1198 }, // Attack (observed/3.3)
    { 243, 1998, 1461, 50, 4, 872, 110, 1198 }, // attack (observed/3.3)
    // dreadguard
    { 243, 2000, 2174, 50, 4, 7, 110, 378 }, // Attack (observed/3.3)
    { 243, 2000, 2174, 50, 4, 872, 110, 378 }, // attack (observed/3.3)
    // dark matter slug
    { 243, 2001, 1479, 50, 4, 7, 110, 611 }, // Attack (observed/3.3)
    { 243, 2001, 1479, 50, 4, 872, 110, 611 }, // attack (observed/3.3)
    // dark matter aurelia
    { 243, 2002, 1481, 50, 4, 7, 110, 641 }, // Attack (observed/3.3)
    { 243, 2002, 1481, 50, 4, 871, 110, 641 }, // attack (observed/3.3)
    // clockwork bug
    { 244, 2016, 1474, 50, 0, 7, 110, 429 }, // Attack (observed/later)
    { 244, 2016, 1474, 50, 0, 872, 110, 429 }, // attack (observed/later)
    // clockwork soldier
    { 244, 2017, 1475, 50, 0, 7, 110, 588 }, // Attack (observed/3.3)
    { 244, 2017, 1475, 50, 0, 872, 110, 588 }, // attack (observed/3.3)
    { 244, 2017, 1475, 50, 0, 1231, 0, 739 }, // Headspin (observed/3.3)
    // clockwork knight
    { 244, 2018, 1477, 50, 0, 7, 110, 703 }, // Attack (observed/3.3)
    { 244, 2018, 1477, 50, 0, 872, 110, 703 }, // attack (observed/3.3)
    { 244, 2018, 1477, 50, 0, 1233, 0, 518 }, // Headspin (observed/3.3)
    // spinner-rook
    { 244, 2019, 1476, 50, 0, 7, 110, 719 }, // Attack (observed/3.3)
    { 244, 2019, 1476, 50, 0, 872, 110, 719 }, // attack (observed/3.3)
    { 244, 2019, 1476, 50, 0, 1236, 0, 5343 }, // Gravity Thrust (observed/3.3)
    // clockwork dreadnaught
    { 244, 2020, 1478, 50, 0, 7, 110, 1492 }, // Attack (observed/3.3)
    { 244, 2020, 1478, 50, 0, 872, 110, 1492 }, // attack (observed/3.3)
    { 244, 2020, 1478, 50, 0, 1238, 0, 2476 }, // Rotoswipe (observed/3.3)
    // clockwork bug
    { 244, 2282, 1474, 50, 0, 7, 110, 428 }, // Attack (observed/later)
    { 244, 2282, 1474, 50, 0, 872, 110, 428 }, // attack (observed/later)
    // Twintania
    { 245, 2021, 1482, 50, 2, 7, 110, 1624 }, // Attack (observed/3.3)
    { 245, 2021, 1482, 50, 2, 1240, 0, 1947 }, // Plummet (observed/3.3)
    { 245, 2021, 1482, 50, 2, 1247, 0, 3076 }, // Divebomb (observed/3.3)
    { 245, 2021, 1482, 50, 2, 1461, 110, 1624 }, // attack (observed/3.3)
    // the scourge of Meracydia
    { 245, 2023, 2176, 50, 0, 7, 110, 825 }, // Attack (observed/3.3)
    { 245, 2023, 2176, 50, 0, 870, 110, 825 }, // attack (observed/3.3)
    { 245, 2023, 2176, 50, 0, 1243, 0, 676 }, // Liquid Hell (observed/3.3)
    // Hygieia
    { 245, 2024, 1483, 50, 0, 7, 110, 554 }, // Attack (observed/3.3)
    { 245, 2024, 1483, 50, 0, 870, 110, 554 }, // attack (observed/3.3)
    // Asclepius
    { 245, 2025, 1484, 50, 0, 7, 110, 1596 }, // Attack (observed/3.3)
    { 245, 2025, 1484, 50, 0, 870, 110, 1596 }, // attack (observed/3.3)
    // Leviathan
    { 281, 2663, 2550, 50, 0, 1853, 305, 1153 }, // Attack (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1855, 145, 211 }, // Aqua Breath (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1859, 100, 605 }, // Waterspout (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1868, 80, 571 }, // Tidal Roar (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1872, 260, 1024 }, // Tidal Wave (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1873, 150, 456 }, // Grand Fall (observed/3.3)
    { 281, 2663, 2550, 50, 0, 1877, 270, 1964 }, // Dread Tide (observed/3.3)
    { 281, 2691, 2552, 50, 0, 1875, 150, 811 }, // Darkness (observed/3.3)
    { 281, 2692, 2553, 50, 0, 871, 224, 138 }, // attack (observed/3.3)
    { 281, 2692, 2553, 50, 0, 1863, 135, 539 }, // Bilgestorm (observed/3.3)
    { 281, 2694, 2551, 50, 0, 1856, 102, 190 }, // Tail Whip (observed/3.3)
    { 281, 2694, 2551, 50, 0, 1857, 88, 702 }, // Scale Darts (observed/3.3)
    { 281, 2694, 2551, 50, 0, 1873, 115, 234 }, // Grand Fall (estimate)
    // wavespine Sahagin
    // Leviathan's tail
    // Ifrit
    { 292, 209, 1185, 50, 0, 451, 244, 475 }, // attack (observed/3.3)
    { 292, 209, 1185, 50, 0, 452, 55, 145 }, // Sear (mapped/3.3)
    { 292, 209, 1185, 50, 0, 457, 195, 1900 }, // Crimson Cyclone (observed/3.3)
    { 292, 209, 1185, 50, 0, 870, 244, 475 }, // attack (observed/3.3)
    { 292, 209, 1185, 50, 0, 1353, 145, 1266 }, // Incinerate (observed/3.3)
    { 292, 209, 1185, 50, 0, 1354, 105, 372 }, // Vulcan Burst (observed/3.3)
    { 292, 209, 1185, 50, 0, 1357, 260, 3200 }, // Hellfire (observed/3.3)
    { 292, 209, 1185, 50, 0, 1358, 150, 1046 }, // Eruption (mapped/3.3)
    { 292, 209, 1185, 50, 0, 1359, 130, 1496 }, // Radiant Plume (mapped/3.3)
    // Titan
    { 293, 247, 1801, 50, 0, 643, 245, 2290 }, // Mountain Buster (observed/3.3)
    { 293, 247, 1801, 50, 0, 872, 288, 547 }, // attack (observed/3.3)
    { 293, 247, 1801, 50, 0, 1052, 160, 1829 }, // Burst (mapped/3.3)
    { 293, 247, 1801, 50, 0, 1360, 135, 1208 }, // Rock Buster (observed/3.3)
    { 293, 247, 1801, 50, 0, 1361, 120, 474 }, // Tumult (observed/3.3)
    { 293, 247, 1801, 50, 0, 1363, 135, 1369 }, // Weight of the Land (mapped/3.3)
    { 293, 247, 1801, 50, 0, 1364, 195, 1596 }, // Landslide (observed/3.3)
    { 293, 247, 1801, 50, 0, 1365, 155, 2026 }, // Geocrush (falloff/3.3)
    { 293, 247, 1801, 50, 0, 1365, 170, 2026 }, // Geocrush (falloff/3.3)
    { 293, 247, 1801, 50, 0, 1366, 260, 1707 }, // Earthen Fury (observed/3.3)
    // bomb boulder
    { 293, 1443, 1803, 50, 0, 1052, 155, 1829 }, // Burst (observed/3.3)
    // Garuda
    { 294, 242, 1644, 50, 0, 870, 260, 685 }, // attack (observed/3.3)
    { 294, 242, 1644, 50, 0, 1379, 110, 770 }, // Friction (observed/3.3)
    { 294, 242, 1644, 50, 0, 1380, 120, 1038 }, // Downburst (observed/3.3)
    { 294, 242, 1644, 50, 0, 1381, 145, 543 }, // Wicked Wheel (observed/3.3)
    { 294, 242, 1644, 50, 0, 1382, 165, 1912 }, // Slipstream (observed/3.3)
    { 294, 242, 1644, 50, 0, 1386, 115, 1580 }, // Great Whirlwind (observed/3.3)
    // Chirada
    { 294, 1566, 1646, 50, 0, 870, 200, 195 }, // attack (observed/3.3)
    { 294, 1566, 1646, 50, 0, 1379, 125, 721 }, // Friction (observed/3.3)
    { 294, 1566, 1646, 50, 0, 1380, 125, 373 }, // Downburst (observed/3.3)
    { 294, 1566, 1646, 50, 0, 1381, 125, 228 }, // Wicked Wheel (observed/3.3)
    { 294, 1566, 1646, 50, 0, 1382, 125, 761 }, // Slipstream (observed/3.3)
    // Suparna
    { 294, 1567, 1645, 50, 0, 870, 200, 191 }, // attack (observed/3.3)
    { 294, 1567, 1645, 50, 0, 1379, 125, 615 }, // Friction (observed/3.3)
    { 294, 1567, 1645, 50, 0, 1380, 125, 459 }, // Downburst (observed/3.3)
    { 294, 1567, 1645, 50, 0, 1381, 125, 193 }, // Wicked Wheel (observed/3.3)
    { 294, 1567, 1645, 50, 0, 1382, 125, 1044 }, // Slipstream (observed/3.3)
    // Ifrit
    { 295, 211, 1185, 50, 0, 7, 110, 1057 }, // Attack (observed/3.3)
    { 295, 211, 1185, 50, 0, 1528, 145, 1944 }, // Incinerate (observed/3.3)
    { 295, 211, 1185, 50, 0, 1531, 105, 443 }, // Vulcan Burst (observed/3.3)
    { 295, 211, 1185, 50, 0, 1536, 225, 1851 }, // Hellfire (observed/3.3)
    // Titan
    { 296, 248, 1801, 50, 0, 7, 110, 666 }, // Attack (observed/3.3)
    { 296, 248, 1801, 50, 0, 1464, 225, 2055 }, // Mountain Buster (observed/3.3)
    { 296, 248, 1801, 50, 0, 1470, 180, 1223 }, // Weight of the Land (mapped/3.3)
    { 296, 248, 1801, 50, 0, 1472, 155, 3286 }, // Geocrush (falloff/3.3)
    // granite gaoler
    { 296, 2290, 2325, 50, 0, 7, 110, 530 }, // Attack (estimate)
    // Garuda
    { 297, 245, 1644, 50, 0, 7, 110, 393 }, // Attack (observed/3.3)
    { 297, 245, 1644, 50, 0, 1380, 120, 545 }, // Downburst (observed/HW)
    { 297, 245, 1644, 50, 0, 1382, 165, 1830 }, // Slipstream (observed/HW)
    { 297, 245, 1644, 50, 0, 1552, 145, 3184 }, // Wicked Wheel (observed/HW)
    { 297, 245, 1644, 50, 0, 1761, 210, 3685 }, // Mistral Song (observed/HW)
    // Chirada
    { 297, 1568, 1646, 50, 0, 7, 110, 477 }, // Attack (observed/3.3)
    // Suparna
    { 297, 1569, 1645, 50, 0, 7, 110, 381 }, // Attack (observed/HW)
    // Rhitahtyn sas Arvina
    { 332, 1439, 2160, 49, 0, 870, 110, 337 }, // attack (observed/3.3)
    { 332, 1439, 2160, 49, 0, 1137, 120, 467 }, // Shield Skewer (observed/3.3)
    { 332, 1439, 2160, 49, 0, 1138, 130, 478 }, // Winds of Tartarus (observed/later)
    { 332, 1439, 2160, 49, 0, 1140, 210, 1224 }, // Shrapnel Shell (observed/3.3)
    { 332, 1439, 2160, 49, 0, 1141, 150, 737 }, // Drill Shot (observed/later)
    { 332, 1439, 2160, 49, 0, 1142, 150, 795 }, // Firebomb (observed/later)
    // 7th Cohort optio
    { 332, 1872, 2159, 49, 0, 717, 120, 473 }, // Fast Blade (observed/3.3)
    { 332, 1872, 2159, 49, 0, 718, 75, 105 }, // Shield Bash (observed/later)
    { 332, 1872, 2159, 49, 0, 870, 110, 367 }, // attack (observed/3.3)
    // the Ultima Weapon
    { 348, 2319, 2137, 50, 0, 1420, 110, 1029 }, // Attack (observed/HW)
    { 348, 2319, 2137, 50, 0, 1503, 180, 948 }, // Viscous Aetheroplasm (observed/HW)
    { 348, 2319, 2137, 50, 0, 1504, 100, 302 }, // Ceruleum Vent (observed/HW)
    { 348, 2319, 2137, 50, 0, 1505, 150, 499 }, // Homing Lasers (observed/HW)
    { 348, 2319, 2137, 50, 0, 1506, 175, 2724 }, // Diffractive Laser (observed/HW)
    { 348, 2319, 2137, 50, 0, 1507, 175, 1571 }, // Magitek Ray (observed/HW)
    { 348, 2319, 2137, 50, 0, 1508, 175, 1486 }, // Magitek Ray (estimate)
    { 348, 2319, 2137, 50, 0, 1509, 175, 1400 }, // Magitek Ray (observed/HW)
    { 348, 2319, 2137, 50, 0, 1514, 145, 1403 }, // Tank Purge (observed/HW)
    { 348, 2319, 2137, 50, 0, 1518, 75, 445 }, // Vulcan Burst (observed/HW)
    { 348, 2319, 2137, 50, 0, 1521, 155, 1102 }, // Radiant Plume (observed/HW)
    { 348, 2319, 2137, 50, 0, 1522, 145, 1050 }, // Weight of the Land (estimate)
    { 348, 2319, 2137, 50, 0, 1524, 160, 1140 }, // Eruption (observed/HW)
    { 348, 2320, 2139, 50, 0, 1525, 210, 1350 }, // Crimson Cyclone (estimate)
    { 348, 2321, 2140, 50, 0, 1520, 180, 1400 }, // Geocrush (estimate)
    { 348, 2322, 2141, 50, 0, 1517, 180, 1050 }, // Mistral Song (estimate)
    { 348, 2322, 2141, 50, 0, 1519, 155, 620 }, // Eye of the Storm (estimate)
    { 348, 2323, 2138, 50, 0, 1510, 175, 706 }, // Aetheroplasm (observed/HW)
    // magitek bit
    { 348, 2325, 2142, 50, 0, 1526, 110, 713 }, // Assault Cannon (observed/HW)
    // rafflesia
    { 355, 2726, 2609, 50, 2, 7, 110, 1934 }, // Attack (observed/later)
    { 355, 2726, 2609, 50, 2, 872, 110, 1934 }, // attack (observed/later)
    { 355, 2726, 2609, 50, 2, 1943, 0, 2736 }, // Bloody Caress (observed/later)
    // dark matter slug
    { 355, 2730, 2622, 50, 0, 7, 110, 965 }, // Attack (observed/later)
    { 355, 2730, 2622, 50, 0, 872, 110, 965 }, // attack (observed/later)
    // lunar golem
    { 355, 2911, 539, 50, 4, 7, 110, 1265 }, // Attack (observed/later)
    { 355, 2911, 539, 50, 4, 872, 110, 1265 }, // attack (observed/later)
    // Melusine
    { 356, 2732, 2610, 50, 2, 7, 110, 1525 }, // Attack (observed/later)
    { 356, 2732, 2610, 50, 2, 870, 110, 1525 }, // attack (observed/later)
    { 356, 2732, 2610, 50, 2, 1960, 0, 2323 }, // Tail Slap (observed/later)
    // lamia deathdancer
    { 356, 2733, 2624, 50, 0, 7, 110, 1560 }, // Attack (observed/later)
    { 356, 2733, 2624, 50, 0, 870, 110, 1560 }, // attack (observed/later)
    { 356, 2733, 2624, 50, 0, 1972, 0, 3590 }, // Tail Slap (observed/later)
    // lamia fatedealer
    { 356, 2734, 2625, 50, 0, 1975, 0, 198 }, // Shot (observed/later)
    { 356, 2734, 2625, 50, 0, 1977, 0, 664 }, // Arrow Deluge (observed/later)
    // maintenance module
    { 356, 2915, 2641, 50, 4, 7, 110, 2242 }, // Attack (observed/later)
    // dreadguard
    { 356, 2918, 2174, 50, 4, 7, 110, 888 }, // Attack (observed/later)
    { 356, 2918, 2174, 50, 4, 872, 110, 888 }, // attack (observed/later)
    // the Avatar
    { 357, 2738, 2611, 50, 2, 7, 110, 1974 }, // Attack (observed/later)
    { 357, 2738, 2611, 50, 2, 1986, 0, 2585 }, // Diffusion Ray (observed/later)
    // clockwork bug
    { 357, 2922, 1474, 50, 4, 7, 110, 719 }, // Attack (observed/later)
    { 357, 2922, 1474, 50, 4, 872, 110, 719 }, // attack (observed/later)
    // clockwork footman
    { 357, 2923, 2647, 50, 4, 7, 110, 1396 }, // Attack (observed/later)
    { 357, 2923, 2647, 50, 4, 872, 110, 1396 }, // attack (observed/later)
    // shaper-rook
    { 357, 2925, 2649, 50, 4, 7, 110, 1002 }, // Attack (observed/later)
    { 357, 2925, 2649, 50, 4, 872, 110, 1002 }, // attack (observed/later)
    // Nael deus Darnus
    { 358, 2742, 2612, 50, 2, 7, 110, 1657 }, // Attack (observed/later)
    { 358, 2742, 2612, 50, 2, 871, 110, 1657 }, // attack (observed/later)
    { 358, 2742, 2612, 50, 2, 2005, 0, 2533 }, // Ravensclaw (observed/later)
    { 358, 2742, 2612, 50, 2, 2006, 0, 6893 }, // Ravensbeak (observed/later)
    { 358, 2742, 2612, 50, 2, 2008, 0, 2097 }, // Iron Chariot (observed/later)
    { 358, 2742, 2612, 50, 2, 2012, 0, 3375 }, // Dalamud Dive (observed/later)
    { 358, 2742, 2612, 50, 2, 2013, 0, 453 }, // Raven Dive (observed/later)
    { 358, 2742, 2612, 50, 2, 2161, 0, 1748 }, // Bahamut's Claw (observed/later)
    // Dalamud spawn
    { 358, 2748, 2634, 50, 0, 7, 110, 1880 }, // Attack (observed/later)
    { 358, 2748, 2634, 50, 0, 872, 110, 1880 }, // attack (observed/later)
    // Leviathan
    { 359, 2802, 2550, 50, 0, 7, 110, 969 }, // Attack (observed/HW)
    { 359, 2802, 2550, 50, 0, 2086, 0, 206 }, // Aqua Breath (observed/HW)
    // Leviathan's tail
    { 359, 2803, 2551, 50, 0, 7, 110, 470 }, // Attack (estimate)
    { 359, 2803, 2551, 50, 0, 2087, 0, 1628 }, // Tail Whip (observed/HW)
    { 359, 2803, 2551, 50, 0, 2088, 0, 1268 }, // Scale Darts (observed/HW)
    // wavespine Sahagin
    { 359, 2808, 2553, 50, 0, 7, 110, 141 }, // Attack (observed/HW)
    { 359, 2808, 2553, 50, 0, 870, 110, 141 }, // attack (observed/HW)
    { 359, 2808, 2553, 50, 0, 1863, 0, 643 }, // Bilgestorm (observed/HW)
    // gyre spume
    { 359, 2809, 2554, 50, 0, 2093, 0, 652 }, // Splash (observed/HW)
    // Whiskerwall Kupdi Koop
    { 364, 229, 718, 50, 0, 7, 110, 741 }, // Attack (observed/3.3)
    { 364, 229, 718, 50, 0, 870, 110, 741 }, // attack (observed/3.3)
    { 364, 229, 718, 50, 0, 2054, 0, 1164 }, // Searing Moglight (observed/3.3)
    // Ruffletuft Kupta Kapa
    { 364, 230, 719, 50, 0, 7, 110, 759 }, // Attack (observed/3.3)
    { 364, 230, 719, 50, 0, 870, 110, 759 }, // attack (observed/3.3)
    { 364, 230, 719, 50, 0, 2052, 0, 1036 }, // Stifling Mogdark (observed/3.3)
    // Woolywart Kupqu Kogi
    { 364, 232, 721, 50, 0, 2061, 0, 360 }, // Moogle Eye Shot (observed/3.3)
    { 364, 232, 721, 50, 0, 2062, 0, 3741 }, // Mograin of Death (observed/3.3)
    // Pukna Pako the Tailturner
    { 364, 235, 724, 50, 0, 2065, 0, 395 }, // Hair Splitter (observed/3.3)
    // Good King Moggle Mog XII
    { 364, 236, 2752, 50, 0, 7, 110, 611 }, // Attack (observed/3.3)
    { 364, 236, 2752, 50, 0, 872, 110, 611 }, // attack (observed/3.3)
    { 364, 236, 2752, 50, 0, 2067, 0, 599 }, // 1000-kuponze Charge (observed/3.3)
    { 364, 236, 2752, 50, 0, 2068, 0, 1069 }, // Mog Creation (observed/3.3)
    // Gilgamesh
    { 366, 2823, 2665, 50, 2, 7, 110, 690 }, // Attack (observed/3.3)
    { 366, 2823, 2665, 50, 2, 871, 110, 690 }, // attack (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2108, 0, 665 }, // Whirlwind Slash (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2109, 0, 197 }, // Whirlwind Slash (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2110, 0, 953 }, // Bitter End (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2112, 0, 803 }, // Pradamante (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2116, 0, 693 }, // Rocket Punch (observed/3.3)
    { 366, 2823, 2665, 50, 2, 2118, 0, 1013 }, // Wind Slash (observed/3.3)
    // Enkidu
    { 366, 2824, 2666, 50, 0, 7, 110, 612 }, // Attack (observed/3.3)
    { 366, 2824, 2666, 50, 0, 871, 110, 612 }, // attack (observed/3.3)
    // crossing bateleur
    { 366, 2826, 2668, 50, 4, 7, 110, 304 }, // Attack (observed/3.3)
    { 366, 2826, 2668, 50, 4, 871, 110, 304 }, // attack (observed/3.3)
    // crossing hippocerf
    { 366, 2827, 2669, 50, 4, 7, 110, 335 }, // Attack (observed/3.3)
    { 366, 2827, 2669, 50, 4, 870, 110, 335 }, // attack (observed/3.3)
    // dhorme chimera
    { 368, 1699, 2162, 50, 0, 7, 110, 305 }, // Attack (observed/3.3)
    { 368, 1699, 2162, 50, 0, 1101, 120, 333 }, // the Lion's Breath (estimate)
    { 368, 1699, 2162, 50, 0, 1102, 140, 388 }, // the Ram's Breath (estimate)
    { 368, 1699, 2162, 50, 0, 1105, 190, 1379 }, // the Dragon's Voice (observed/3.3)
    { 368, 1699, 2162, 50, 0, 1337, 130, 1484 }, // the Dragon's Breath (observed/3.3)
    { 368, 1699, 2162, 50, 0, 1338, 190, 1941 }, // the Dragon's Voice (observed/3.3)
    // hydra
    { 369, 1697, 2161, 50, 0, 7, 110, 259 }, // Attack (observed/3.3)
    { 369, 1697, 2161, 50, 0, 683, 130, 2261 }, // White Breath (observed/later)
    { 369, 1697, 2161, 50, 0, 687, 140, 1023 }, // Ball of Ice (observed/later)
    { 369, 1697, 2161, 50, 0, 689, 150, 1905 }, // Radiant Breath (observed/3.3)
    { 369, 1697, 2161, 50, 0, 1278, 180, 1895 }, // Triumvirate (observed/3.3)
    { 369, 1697, 2161, 50, 0, 1279, 140, 1613 }, // Mean Thrash (observed/3.3)
    { 369, 1697, 2161, 50, 0, 1280, 160, 1883 }, // Fear Itself (observed/3.3)
    // wyvern
    { 369, 1698, 656, 49, 0, 7, 110, 158 }, // Attack (estimate)
    // Scylla
    { 372, 3009, 2809, 50, 0, 7, 110, 899 }, // Attack (observed/3.3)
    { 372, 3009, 2809, 50, 0, 872, 110, 899 }, // attack (observed/3.3)
    { 372, 3009, 2809, 50, 0, 2317, 0, 2224 }, // Ancient Flare (observed/3.3)
    { 372, 3009, 2809, 50, 0, 2319, 0, 865 }, // Unholy (observed/3.3)
    { 372, 3009, 2809, 50, 0, 2321, 0, 996 }, // Topple (observed/3.3)
    { 372, 3009, 2809, 50, 0, 2329, 0, 1352 }, // Firewalker (observed/3.3)
    // shinobi
    { 372, 3016, 2803, 50, 0, 7, 110, 475 }, // Attack (observed/3.3)
    { 372, 3016, 2803, 50, 0, 870, 110, 475 }, // attack (observed/3.3)
    // kunoichi
    { 372, 3017, 2802, 50, 0, 7, 110, 557 }, // Attack (observed/3.3)
    { 372, 3017, 2802, 50, 0, 870, 110, 557 }, // attack (observed/3.3)
    // Dark General
    { 372, 3018, 2801, 50, 0, 7, 110, 558 }, // Attack (observed/later)
    { 372, 3018, 2801, 50, 0, 870, 110, 558 }, // attack (observed/later)
    // Oceanus
    { 372, 3019, 2800, 50, 0, 7, 110, 495 }, // Attack (observed/later)
    { 372, 3019, 2800, 50, 0, 870, 110, 495 }, // attack (observed/later)
    // yellow dragon
    { 372, 3020, 2799, 50, 0, 7, 110, 391 }, // Attack (observed/3.3)
    { 372, 3020, 2799, 50, 0, 870, 110, 391 }, // attack (observed/3.3)
    // Acheron
    { 372, 3022, 2795, 50, 0, 7, 110, 434 }, // Attack (observed/3.3)
    { 372, 3022, 2795, 50, 0, 870, 110, 434 }, // attack (observed/3.3)
    { 372, 3022, 2795, 50, 0, 1725, 0, 674 }, // Great Divide (observed/3.3)
    // green dragon
    { 372, 3023, 2798, 50, 0, 7, 110, 758 }, // Attack (observed/3.3)
    { 372, 3023, 2798, 50, 0, 870, 110, 758 }, // attack (observed/3.3)
    // red dragon
    { 372, 3026, 2797, 50, 0, 7, 110, 997 }, // Attack (observed/later)
    { 372, 3026, 2797, 50, 0, 870, 110, 997 }, // attack (observed/later)
    // Azer
    { 372, 3027, 2792, 50, 0, 7, 110, 693 }, // Attack (observed/3.3)
    { 372, 3027, 2792, 50, 0, 872, 110, 693 }, // attack (observed/3.3)
    // Abaia
    { 372, 3028, 2807, 50, 0, 7, 110, 905 }, // Attack (observed/3.3)
    { 372, 3028, 2807, 50, 0, 870, 110, 905 }, // attack (observed/3.3)
    // Haokah
    { 372, 3029, 2791, 50, 0, 7, 110, 957 }, // Attack (observed/3.3)
    { 372, 3029, 2791, 50, 0, 872, 110, 957 }, // attack (observed/3.3)
    // Glasya Labolas
    { 372, 3031, 2815, 50, 0, 7, 110, 821 }, // Attack (observed/3.3)
    { 372, 3031, 2815, 50, 0, 872, 110, 821 }, // attack (observed/3.3)
    { 372, 3031, 2815, 50, 0, 2346, 0, 1253 }, // Astral Punch (observed/3.3)
    { 372, 3031, 2815, 50, 0, 2349, 0, 464 }, // Blood Moon (observed/3.3)
    { 372, 3031, 2815, 50, 0, 2353, 0, 1449 }, // Vile Utterance (observed/later)
    // Xande
    { 372, 3035, 2824, 50, 0, 7, 110, 865 }, // Attack (observed/3.3)
    { 372, 3035, 2824, 50, 0, 872, 110, 865 }, // attack (observed/3.3)
    { 372, 3035, 2824, 50, 0, 2354, 0, 1349 }, // Double Axe Handle (observed/3.3)
    { 372, 3035, 2824, 50, 0, 2355, 0, 1286 }, // Knuckle Press (observed/3.3)
    { 372, 3035, 2824, 50, 0, 2356, 0, 1399 }, // Burning Rave (observed/3.3)
    { 372, 3035, 2824, 50, 0, 2359, 0, 1022 }, // Ancient Quake (observed/3.3)
    { 372, 3035, 2824, 50, 0, 2361, 0, 4606 }, // Ancient Quaga (observed/3.3)
    // Amon
    { 372, 3040, 2821, 50, 0, 7, 110, 582 }, // Attack (observed/3.3)
    { 372, 3040, 2821, 50, 0, 872, 110, 582 }, // attack (observed/3.3)
    { 372, 3040, 2821, 50, 0, 2379, 0, 1596 }, // Coloratura (observed/3.3)
    { 372, 3040, 2821, 50, 0, 2380, 0, 551 }, // Firaga Forte (observed/3.3)
    { 372, 3040, 2821, 50, 0, 2382, 0, 981 }, // Blizzaga Forte (observed/3.3)
    // experimental by-product #33
    { 372, 3043, 2818, 50, 0, 7, 110, 576 }, // Attack (observed/3.3)
    { 372, 3043, 2818, 50, 0, 872, 110, 576 }, // attack (observed/3.3)
    // experimental by-product #66
    { 372, 3044, 2817, 50, 0, 7, 110, 456 }, // Attack (observed/later)
    { 372, 3044, 2817, 50, 0, 872, 110, 456 }, // attack (observed/later)
    // Kichiknebik
    { 372, 3046, 2826, 50, 0, 7, 110, 1795 }, // Attack (observed/later)
    { 372, 3046, 2826, 50, 0, 870, 110, 1795 }, // attack (observed/later)
    // Ramuh
    { 374, 2987, 2832, 50, 0, 2274, 175, 1990 }, // Shock Strike (observed/3.3)
    { 374, 2987, 2832, 50, 0, 2275, 155, 1670 }, // Thunderspark (observed/3.3)
    { 374, 2987, 2832, 50, 0, 2277, 140, 641 }, // Thunderstorm (observed/3.3)
    { 374, 2987, 2832, 50, 0, 2278, 95, 411 }, // Thunderstorm (observed/3.3)
    { 374, 2987, 2832, 50, 0, 2279, 260, 354 }, // Judgment Bolt (observed/3.3)
    { 374, 2987, 2832, 50, 0, 2446, 333, 891 }, // Attack (observed/3.3)
    // grey arbiter
    { 374, 2989, 2833, 50, 0, 2282, 105, 514 }, // Thunderbolt (observed/3.3)
    // Ramuh
    { 375, 2990, 2832, 50, 0, 7, 110, 787 }, // Attack (observed/3.3)
    { 375, 2990, 2832, 50, 0, 2284, 0, 1975 }, // Shock Strike (observed/3.3)
    { 375, 2990, 2832, 50, 0, 2285, 0, 4474 }, // Thunderspark (observed/3.3)
    { 375, 2990, 2832, 50, 0, 2288, 0, 2163 }, // Thunderstorm (observed/3.3)
    // Shiva
    { 377, 3100, 2994, 50, 2, 2454, 195, 1488 }, // Icebrand (observed/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 95, 1137 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 104, 1245 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 113, 1352 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 122, 1460 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 131, 1568 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 140, 1676 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 149, 1783 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 158, 1891 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 167, 1999 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 176, 2106 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 185, 2214 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 194, 2322 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 203, 2430 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 212, 2537 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 221, 2645 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 230, 2753 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2456, 239, 2860 }, // Hailstorm (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 417, 1084 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 458, 1191 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 499, 1297 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 540, 1404 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 581, 1510 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 622, 1617 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 663, 1723 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 704, 1830 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 745, 1937 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 786, 2043 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 827, 2150 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 868, 2256 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 909, 2363 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 950, 2470 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 991, 2576 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 1032, 2683 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2458, 1073, 2789 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 417, 981 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 458, 1077 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 499, 1174 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 540, 1270 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 581, 1367 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 622, 1463 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 663, 1560 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 704, 1656 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 745, 1753 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 786, 1849 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 827, 1946 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 868, 2042 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 909, 2138 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 950, 2235 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 991, 2331 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 1032, 2428 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2459, 1073, 2524 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2460, 145, 867 }, // Absolute Zero (observed/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 110, 1634 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 121, 1797 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 132, 1961 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 143, 2124 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 154, 2288 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 165, 2451 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 176, 2614 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 187, 2778 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 198, 2941 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 209, 3105 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 220, 3268 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 231, 3431 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 242, 3595 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 253, 3758 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 264, 3922 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 275, 4085 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2462, 286, 4248 }, // Icicle Impact (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 417, 1045 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 458, 1148 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 499, 1250 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 540, 1353 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 581, 1456 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 622, 1559 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 663, 1661 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 704, 1764 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 745, 1867 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 786, 1970 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 827, 2072 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 868, 2175 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 909, 2278 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 950, 2381 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 991, 2483 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 1032, 2586 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2463, 1073, 2689 }, // attack (stance/3.3)
    { 377, 3100, 2994, 50, 2, 2464, 165, 99 }, // Heavenly Strike (observed/3.3)
    { 377, 3100, 2994, 50, 2, 2465, 175, 2444 }, // Glacier Bash (observed/3.3)
    { 377, 3100, 2994, 50, 2, 2466, 260, 813 }, // Diamond Dust (mapped/3.3)
    // ice soldier
    { 377, 3104, 2995, 50, 0, 870, 213, 141 }, // attack (observed/3.3)
    // rafflesia
    { 380, 3131, 2609, 50, 2, 7, 110, 1934 }, // Attack (estimate)
    // Melusine
    { 381, 3138, 2610, 50, 2, 7, 110, 1097 }, // Attack (observed/3.3)
    { 381, 3138, 2610, 50, 2, 870, 110, 1097 }, // attack (observed/3.3)
    { 381, 3138, 2610, 50, 2, 2507, 0, 1732 }, // Tail Slap (observed/3.3)
    { 381, 3138, 2610, 50, 2, 2508, 0, 2451 }, // Red Lotus Blade (observed/3.3)
    { 381, 3138, 2610, 50, 2, 2509, 0, 3081 }, // Circle of Flames (observed/3.3)
    { 381, 3138, 2610, 50, 2, 2510, 0, 1937 }, // Circle Blade (observed/3.3)
    // lamia deathdancer
    { 381, 3139, 2624, 50, 0, 7, 110, 2026 }, // Attack (observed/3.3)
    { 381, 3139, 2624, 50, 0, 870, 110, 2026 }, // attack (observed/3.3)
    { 381, 3139, 2624, 50, 0, 2519, 0, 4430 }, // Tail Slap (observed/3.3)
    { 381, 3139, 2624, 50, 0, 2520, 0, 3318 }, // Circle Blade (observed/3.3)
    // lamia fatedealer
    { 381, 3140, 2625, 50, 0, 2522, 0, 189 }, // Shot (observed/3.3)
    { 381, 3140, 2625, 50, 0, 2523, 0, 1190 }, // Aimed Shot (observed/3.3)
    { 381, 3140, 2625, 50, 0, 2524, 0, 865 }, // Arrow Deluge (observed/3.3)
    // maintenance module
    { 381, 3164, 2641, 50, 4, 7, 110, 1998 }, // Attack (observed/3.3)
    // Allagan cobra
    { 381, 3166, 2643, 50, 4, 7, 110, 1173 }, // Attack (observed/3.3)
    { 381, 3166, 2643, 50, 4, 870, 110, 1173 }, // attack (observed/3.3)
    // dreadguard
    { 381, 3167, 2174, 50, 4, 7, 110, 661 }, // Attack (observed/3.3)
    { 381, 3167, 2174, 50, 4, 872, 110, 661 }, // attack (observed/3.3)
    // lamia dancer
    { 381, 3168, 2644, 50, 4, 7, 110, 801 }, // Attack (observed/3.3)
    { 381, 3168, 2644, 50, 4, 870, 110, 801 }, // attack (observed/3.3)
    // the Avatar
    { 382, 3144, 2611, 50, 2, 7, 110, 1974 }, // Attack (estimate)
    // Nael deus Darnus
    { 383, 3147, 2612, 50, 2, 7, 110, 1657 }, // Attack (estimate)
    // Odin
    { 394, 882, 887, 50, 0, 7, 110, 1078 }, // Attack (observed/HW)
    { 394, 882, 887, 50, 0, 3141, 280, 5233 }, // Sanngetall (mapped/HW)
    { 394, 882, 887, 50, 0, 3144, 140, 1817 }, // Einherjar (observed/HW)
    { 394, 882, 887, 50, 0, 3145, 170, 680 }, // Valknut (estimate)
    { 394, 882, 887, 50, 0, 3147, 130, 520 }, // Hall of Stone (estimate)
    { 394, 882, 887, 50, 0, 3149, 145, 1119 }, // Hall of Lead (mapped/HW)
    { 394, 882, 887, 50, 0, 3151, 155, 620 }, // Gungnir (estimate)
    { 394, 882, 887, 50, 0, 3152, 180, 720 }, // Gagnrath (estimate)
    // Gungnir
    { 394, 1631, 1858, 50, 0, 3153, 95, 923 }, // Gungnir (observed/HW)
    // dark aether isten
    { 426, 132, 3289, 50, 0, 3440, 95, 225 }, // Rot Gas (estimate)
    // dark aether sina
    { 426, 132, 3290, 50, 0, 3440, 95, 225 }, // Rot Gas (estimate)
    // Nabriales
    { 426, 3349, 3287, 50, 2, 7, 110, 500 }, // Attack (estimate)
    { 426, 3349, 3287, 50, 2, 3432, 175, 1867 }, // Spark (mapped/3.3)
    { 426, 3349, 3287, 50, 2, 3433, 185, 2520 }, // Spark (mapped/3.3)
    { 426, 3349, 3287, 50, 2, 3434, 165, 2892 }, // End of Days (mapped/later)
    { 426, 3349, 3287, 50, 2, 3437, 145, 1541 }, // Quake III (mapped/3.3)
    { 426, 3349, 3287, 50, 2, 3437, 260, 1541 }, // Quake III (mapped/3.3)
    // Ravana
    { 432, 3764, 3660, 53, 2, 7, 110, 564 }, // Attack (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3715, 205, 1481 }, // Blinding Blade (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3719, 190, 800 }, // Prelude to Slaughter (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3723, 190, 966 }, // Slaughter (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3726, 190, 1156 }, // Slaughter (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3727, 185, 668 }, // Tapasya (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3728, 185, 665 }, // Tapasya (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3729, 140, 637 }, // Atma-Linga (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3735, 260, 1327 }, // Chandrahas (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3738, 160, 1236 }, // Pillars of Heaven (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3739, 195, 948 }, // Surpanakha (observed/3.3)
    { 432, 3764, 3660, 53, 2, 3751, 215, 860 }, // Swift Liberation (estimate)
    { 432, 3764, 3660, 53, 2, 5093, 110, 569 }, // Attack (observed/3.3)
    { 432, 3766, 3661, 53, 0, 7, 110, 233 }, // Attack (estimate)
    { 432, 3766, 3661, 53, 0, 3731, 140, 297 }, // Bloody Fuller (estimate)
    { 432, 3766, 3661, 53, 0, 5015, 150, 454 }, // Fire (observed/3.3)
    { 432, 3768, 3662, 53, 0, 7, 110, 233 }, // Attack (estimate)
    { 432, 3768, 3662, 53, 0, 3731, 120, 254 }, // Bloody Fuller (estimate)
    { 432, 3768, 3662, 53, 0, 5016, 120, 94 }, // Blizzard (observed/3.3)
    // moon gana
    // spirit gana
    // Bismarck
    { 436, 3820, 3649, 57, 2, 4010, 165, 232 }, // Cetacean Rage (mapped/3.3)
    { 436, 3820, 3649, 57, 2, 4011, 150, 839 }, // Baleen Bomb (mapped/3.3)
    { 436, 3820, 3649, 57, 2, 4012, 165, 657 }, // Rain Storm (estimate)
    { 436, 3820, 3649, 57, 2, 4016, 160, 627 }, // Lightning Bolt (mapped/3.3)
    { 436, 3820, 3649, 57, 2, 4019, 150, 597 }, // Whale Song (estimate)
    { 436, 3820, 3649, 57, 2, 4020, 260, 1040 }, // Breach Blast (mapped/3.3)
    { 436, 3820, 3649, 57, 2, 4918, 165, 232 }, // Cetacean Rage (observed/3.3)
    { 436, 3820, 3649, 57, 2, 4932, 150, 839 }, // Baleen Bomb (observed/3.3)
    { 436, 3820, 3649, 57, 2, 4933, 95, 185 }, // Vacuum Wave (observed/3.3)
    { 436, 3820, 3649, 57, 2, 4936, 160, 627 }, // Lightning Bolt (observed/3.3)
    { 436, 3820, 3649, 57, 2, 5062, 260, 1040 }, // Breach Blast (observed/3.3)
    { 436, 3820, 3649, 57, 2, 5064, 120, 406 }, // Atmospheric Disruption (observed/3.3)
    { 436, 3822, 3654, 57, 0, 7, 110, 313 }, // Attack (observed/3.3)
    { 436, 3822, 3654, 57, 0, 4015, 145, 413 }, // Sharp Gust (estimate)
    { 436, 3822, 3654, 57, 0, 4031, 145, 883 }, // Dry Fin (observed/3.3)
    { 436, 3824, 3655, 57, 0, 7, 110, 279 }, // Attack (observed/3.3)
    { 436, 3824, 3655, 57, 0, 4016, 135, 627 }, // Lightning Bolt (mapped/3.3)
    { 436, 3824, 3655, 57, 0, 4033, 135, 786 }, // Wet Fin (observed/3.3)
    { 436, 4380, 3651, 57, 0, 7, 110, 228 }, // Attack (estimate)
    { 436, 4380, 3651, 57, 0, 4021, 130, 269 }, // Windcaller (estimate)
    { 436, 4380, 3651, 57, 0, 4021, 140, 290 }, // Windcaller (estimate)
    { 436, 4381, 3652, 57, 0, 7, 110, 605 }, // Attack (observed/3.3)
    { 436, 4381, 3652, 57, 0, 4015, 155, 620 }, // Sharp Gust (estimate)
    { 436, 4381, 3652, 57, 0, 4928, 155, 677 }, // Howling Wing (observed/3.3)
    { 436, 4382, 3653, 57, 0, 7, 110, 228 }, // Attack (estimate)
    { 436, 4382, 3653, 57, 0, 4029, 150, 381 }, // Powerful Gust (observed/3.3)
    { 436, 4382, 3653, 57, 0, 4929, 150, 504 }, // Extreme Wind (observed/3.3)
    // so'sanuwa
    // ul'sanuwa
    // nat'maii Vundu
    // lan'maii Vundu
    // vuk'maii Vundu
    // King Thordan
    { 437, 4211, 3632, 60, 0, 7, 110, 316 }, // Attack (observed/3.3)
    { 437, 4211, 3632, 60, 0, 4192, 100, 287 }, // Ascalon's Mercy (estimate)
    { 437, 4211, 3632, 60, 0, 4192, 125, 359 }, // Ascalon's Mercy (estimate)
    { 437, 4211, 3632, 60, 0, 4195, 100, 532 }, // Lightning Storm (observed/3.3)
    { 437, 4211, 3632, 60, 0, 4197, 100, 287 }, // Meteorain (estimate)
    { 437, 4211, 3632, 60, 0, 4198, 125, 715 }, // Ancient Quaga (observed/3.3)
    { 437, 4211, 3632, 60, 0, 4201, 125, 613 }, // the Dragon's Gaze (observed/3.3)
    // Ser Zephirin
    { 437, 4212, 3633, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4212, 3633, 60, 0, 4205, 100, 140 }, // Sacred Cross (observed/3.3)
    // Ser Adelphel
    { 437, 4213, 3634, 60, 0, 7, 110, 291 }, // Attack (observed/3.3)
    { 437, 4213, 3634, 60, 0, 4208, 100, 265 }, // Holy Bladedance (estimate)
    // Ser Janlenoux
    { 437, 4214, 3635, 60, 0, 7, 110, 290 }, // Attack (observed/3.3)
    { 437, 4214, 3635, 60, 0, 4206, 100, 264 }, // Heavenly Slash (estimate)
    // Ser Vellguine
    { 437, 4215, 3636, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4215, 3636, 60, 0, 4222, 100, 205 }, // Spiral Thrust (estimate)
    // Ser Paulecrain
    { 437, 4216, 3637, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4216, 3637, 60, 0, 4223, 100, 611 }, // Spiral Pierce (observed/3.3)
    // Ser Ignasse
    { 437, 4217, 3638, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4217, 3638, 60, 0, 4222, 100, 205 }, // Spiral Thrust (estimate)
    // Ser Grinnaux
    { 437, 4218, 3639, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4218, 3639, 60, 0, 4213, 100, 205 }, // Dimensional Collapse (estimate)
    // Ser Hermenost
    { 437, 4219, 3640, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4219, 3640, 60, 0, 4215, 100, 176 }, // Conviction (observed/3.3)
    // Ser Guerrique
    { 437, 4220, 3641, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4220, 3641, 60, 0, 4219, 100, 428 }, // Heavy Impact (observed/3.3)
    // Ser Charibert
    { 437, 4221, 3642, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4221, 3642, 60, 0, 4228, 100, 205 }, // Heavensflame (estimate)
    // Ser Haumeric
    { 437, 4222, 3643, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4222, 3643, 60, 0, 4229, 100, 205 }, // Heavensflame (estimate)
    // Ser Noudenet
    { 437, 4223, 3644, 60, 0, 7, 110, 226 }, // Attack (estimate)
    { 437, 4223, 3644, 60, 0, 4197, 100, 205 }, // Meteorain (estimate)
  };
}
