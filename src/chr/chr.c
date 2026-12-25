/* TimeSplitters (USA) v2.00, chr/chr.c. */
#include "../../include/car_layout.h"
#include "../../include/types.h"
#include "../../include/hittest.h"
#include "../../include/boss.h"
#include "../../include/chr.h"
#include "../../include/chr_layout.h"
#include "../../include/bullet_layout.h"
#include "../../include/chr.h"
#include "../../include/enemy.h"
#include "../../include/game.h"
#include "../../include/lv.h"







void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);


void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
void propDrop(void *prop, ChrGunClear *chr, void *hand);

/**
 * Voice lines of the defaultmale sound group.
 * @behavior Voice of the chrs unnamed types 39, 59, 65, 66, 67, 68, 73, 74, 75, 76, 77, 78.
 */
ChrSounds soundgroup_defaultmale = {
    { 785, 786, 787, 788, 789, 790, 791, 792, 793, 798, 799, 0, 0, 0, 0, 0, 0, 0 },
    { 794, 795, 796, 797, 800, 801 },
    0
};

/**
 * Voice lines of the F_COP sound group.
 * @behavior Voice of chrs type 1 (Lt Malone).
 */
ChrSounds soundgroup_F_COP = {
    { 1185, 1186, 1187, 1188, 1189, 1190, 1191, 1192, 1193, 1194, 1195, 0, 0, 0, 0, 0, 0, 0 },
    { 1196, 1197, 1198, 1199, 1200, 1201 },
    285
};

/**
 * Voice lines of the F_ANGEL sound group.
 * @behavior Voice of chrs type 7 (Angel Perez).
 */
ChrSounds soundgroup_F_ANGEL = {
    { 419, 420, 421, 423, 426, 428, 429, 430, 432, 433, 434, 0, 0, 0, 0, 0, 0, 0 },
    { 422, 424, 425, 427, 431, 435 },
    282
};

/**
 * Voice lines of the M_MRBIG sound group.
 * @behavior Voice of chrs type 29 (Mr Big).
 */
ChrSounds soundgroup_M_MRBIG = {
    { 437, 438, 441, 444, 445, 446, 447, 448, 450, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 436, 439, 440, 442, 443, 449 },
    276
};

/**
 * Voice lines of the M_FUTCOP sound group.
 * @behavior Voice of chrs type 4 (Deacon Swain).
 */
ChrSounds soundgroup_M_FUTCOP = {
    { 451, 452, 453, 455, 456, 457, 458, 460, 462, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 454, 459, 461, 463, 464, 465 },
    277
};

/**
 * Voice lines of the M_GRAVEN sound group.
 * @behavior Voice of chrs type 14 (Dr Seth Graven).
 */
ChrSounds soundgroup_M_GRAVEN = {
    { 466, 468, 469, 470, 472, 473, 474, 477, 478, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 467, 471, 475, 476, 479, 480 },
    275
};

/**
 * Voice lines of the M_LUMBERJACK sound group.
 * @behavior Voice of chrs type 27 (Lumberjack).
 */
ChrSounds soundgroup_M_LUMBERJACK = {
    { 481, 482, 487, 490, 491, 492, 493, 494, 495, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 483, 484, 485, 486, 488, 489 },
    261
};

/**
 * Voice lines of the M_CAPT_ASH sound group.
 * @behavior Voice of chrs type 12 (Captain Ash).
 */
ChrSounds soundgroup_M_CAPT_ASH = {
    { 498, 499, 500, 503, 504, 507, 508, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 496, 497, 501, 502, 505, 506 },
    271
};

/**
 * Voice lines of the C_BADASS sound group.
 * @behavior Voice of chrs type 38 (Badass Cyborg).
 */
ChrSounds soundgroup_C_BADASS = {
    { 509, 511, 512, 513, 514, 515, 521, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 510, 516, 517, 518, 519, 520 },
    298
};

/**
 * Voice lines of the F_LADYJAYNE sound group.
 * @behavior Voice of chrs type 13 (Lady Jayne).
 */
ChrSounds soundgroup_F_LADYJAYNE = {
    { 522, 523, 524, 526, 529, 530, 532, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 525, 527, 528, 531, 533, 534 },
    278
};

/**
 * Voice lines of the M_RESDOG sound group.
 * @behavior Voice of chrs type 2 (Fingers McKenzie).
 */
ChrSounds soundgroup_M_RESDOG = {
    { 535, 536, 538, 539, 541, 545, 546, 547, 548, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 537, 540, 542, 543, 544, 549 },
    261
};

/**
 * Voice lines of the F_SCIENTIST sound group.
 * @behavior Voice of chrs type 15 (Dr Katje Nadir).
 */
ChrSounds soundgroup_F_SCIENTIST = {
    { 550, 551, 552, 553, 554, 555, 558, 559, 560, 561, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 556, 557, 562, 563, 564, 565 },
    280
};

/**
 * Voice lines of the F_FUTCOP sound group.
 * @behavior Voice of chrs type 5 (Chastity Detroit).
 */
ChrSounds soundgroup_F_FUTCOP = {
    { 568, 570, 571, 572, 576, 566, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 577, 567, 569, 573, 574, 575 },
    260
};

/**
 * Voice lines of the F_STEWARDESS sound group.
 * @behavior Voice of chrs type 54 (Stewardess).
 */
ChrSounds soundgroup_F_STEWARDESS = {
    { 578, 579, 580, 581, 583, 584, 586, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 582, 585, 587, 588, 589, 590 },
    257
};

/**
 * Voice lines of the X_BUNNYGIRL sound group.
 * @behavior Voice of chrs type 23 (Fun-Bunny).
 */
ChrSounds soundgroup_X_BUNNYGIRL = {
    { 1129, 1130, 1131, 1133, 1135, 1136, 1137, 1138, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1132, 1134, 1139, 1140, 1141, 1142 },
    301
};

/**
 * Voice lines of the F_SWAT sound group.
 * @behavior Voice of chrs type 58 (Female Soldier).
 */
ChrSounds soundgroup_F_SWAT = {
    { 591, 594, 595, 596, 597, 601, 602, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 592, 593, 598, 599, 600, 603 },
    292
};

/**
 * Voice lines of the F_SWAT2 sound group.
 * @behavior Voice of chrs type 53 (Female SWAT).
 */
ChrSounds soundgroup_F_SWAT2 = {
    { 591, 594, 595, 596, 597, 601, 602, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 592, 593, 598, 599, 600, 603 },
    278
};

/**
 * Voice lines of the U_PRIEST sound group.
 * @behavior Voice of chrs type 49 (Priest Mutant).
 */
ChrSounds soundgroup_U_PRIEST = {
    { 605, 606, 607, 608, 611, 613, 614, 615, 616, 617, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 604, 609, 610, 612, 618, 619 },
    294
};

/**
 * Voice lines of the M_WAITER sound group.
 * @behavior Voice of chrs type 28 (Waiter).
 */
ChrSounds soundgroup_M_WAITER = {
    { 620, 622, 624, 625, 626, 627, 628, 632, 633, 635, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 621, 623, 629, 630, 631, 634 },
    299
};

/**
 * Voice lines of the Z_JACKET sound group.
 * @behavior Voice of chrs type 42 (Jacket Zombie).
 */
ChrSounds soundgroup_Z_JACKET = {
    { 638, 639, 640, 644, 645, 646, 648, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 636, 637, 641, 642, 643, 647 },
    287
};

/**
 * Voice lines of the Z_SKULL sound group.
 * @behavior No chrs entry points at it.
 */
ChrSounds soundgroup_Z_SKULL = {
    { 650, 656, 657, 651, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 649, 651, 652, 653, 654, 655 },
    268
};

/**
 * Voice lines of the U_OVERALL sound group.
 * @behavior Voice of chrs type 48 (Overall Mutant).
 */
ChrSounds soundgroup_U_OVERALL = {
    { 650, 656, 657, 651, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 649, 651, 652, 653, 654, 655 },
    264
};

/**
 * Voice lines of the Z_GENERIC sound group.
 * @behavior No chrs entry points at it.
 */
ChrSounds soundgroup_Z_GENERIC = {
    { 658, 659, 663, 664, 665, 668, 669, 670, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 660, 661, 662, 666, 667, 671 },
    0
};

/**
 * Voice lines of the Z_SKULL2 sound group.
 * @behavior Voice of chrs type 64 (Skull Zombie).
 */
ChrSounds soundgroup_Z_SKULL2 = {
    { 658, 659, 663, 664, 665, 668, 669, 670, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 660, 661, 662, 666, 667, 671 },
    268
};

/**
 * Voice lines of the Z_BROWN sound group.
 * @behavior Voice of chrs type 43 (Brown Zombie).
 */
ChrSounds soundgroup_Z_BROWN = {
    { 658, 659, 663, 664, 665, 668, 669, 670, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 660, 661, 662, 666, 667, 671 },
    287
};

/**
 * Voice lines of the Z_GREEN sound group.
 * @behavior Voice of chrs type 44 (Green Zombie).
 */
ChrSounds soundgroup_Z_GREEN = {
    { 658, 659, 663, 664, 665, 668, 669, 670, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 660, 661, 662, 666, 667, 671 },
    268
};

/**
 * Voice lines of the U_HICK sound group.
 * @behavior Voice of chrs type 45 (Hick Hyde).
 */
ChrSounds soundgroup_U_HICK = {
    { 672, 673, 674, 675, 679, 682, 683, 685, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 676, 677, 678, 680, 681, 684 },
    274
};

/**
 * Voice lines of the Z_POLICE sound group.
 * @behavior Voice of chrs type 40 (Police Zombie).
 */
ChrSounds soundgroup_Z_POLICE = {
    { 686, 687, 688, 689, 690, 691, 692, 693, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 694, 695, 696, 697, 698, 699 },
    287
};

/**
 * Voice lines of the X_DUCKMAN sound group.
 * @behavior Voice of chrs type 20 (Duckman).
 */
ChrSounds soundgroup_X_DUCKMAN = {
    { 700, 701, 702, 703, 705, 706, 707, 709, 710, 711, 713, 0, 0, 0, 0, 0, 0, 0 },
    { 704, 708, 712, 714, 715, 716 },
    272
};

/**
 * Voice lines of the M_COP sound group.
 * @behavior Voice of chrs type 0 (Harry Tipper).
 */
ChrSounds soundgroup_M_COP = {
    { 717, 718, 719, 720, 723, 725, 726, 730, 731, 732, 733, 0, 0, 0, 0, 0, 0, 0 },
    { 721, 722, 724, 727, 728, 729 },
    256
};

/**
 * Voice lines of the X_IMPERSONATOR sound group.
 * @behavior Voice of chrs type 21 (Impersonator).
 */
ChrSounds soundgroup_X_IMPERSONATOR = {
    { 734, 735, 736, 737, 738, 739, 741, 747, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 740, 742, 743, 744, 745, 746 },
    279
};

/**
 * Voice lines of the C_TUXEDO sound group.
 * @behavior Voice of chrs type 37 (Tuxedo Cyborg).
 */
ChrSounds soundgroup_C_TUXEDO = {
    { 749, 751, 752, 755, 758, 759, 760, 761, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 748, 750, 753, 754, 756, 757 },
    291
};

/**
 * Voice lines of the U_INSECT sound group.
 * @behavior Voice of chrs type 47 (Insect Mutant).
 */
ChrSounds soundgroup_U_INSECT = {
    { 762, 763, 764, 766, 768, 769, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 765, 767, 770, 771, 772, 773 },
    284
};

/**
 * Voice lines of the F_ROBOT sound group.
 * @behavior Voice of chrs type 9 (Gretel).
 */
ChrSounds soundgroup_F_ROBOT = {
    { 775, 776, 777, 778, 779, 782, 783, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 774, 780, 781, 782, 783, 784 },
    269
};

/**
 * Voice lines of the Z_TEETHMUMMY sound group.
 * @behavior Voice of chrs type 60 (Teeth Mummy).
 */
ChrSounds soundgroup_Z_TEETHMUMMY = {
    { 802, 804, 806, 810, 811, 812, 813, 814, 816, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 803, 815, 805, 807, 808, 809 },
    287
};

/**
 * Voice lines of the Z_EYESMUMMY sound group.
 * @behavior Voice of chrs type 61 (Eyes Mummy).
 */
ChrSounds soundgroup_Z_EYESMUMMY = {
    { 802, 804, 806, 810, 811, 812, 813, 814, 816, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 803, 815, 805, 807, 808, 809 },
    268
};

/**
 * Voice lines of the F_RESDOG sound group.
 * @behavior Voice of chrs type 3 (Ravelle Velvet).
 */
ChrSounds soundgroup_F_RESDOG = {
    { 821, 822, 823, 824, 826, 827, 829, 830, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 817, 818, 819, 820, 825, 828 },
    273
};

/**
 * Voice lines of the F_ZOMBIE sound group.
 * @behavior Voice of chrs type 41 (Girl Zombie).
 */
ChrSounds soundgroup_F_ZOMBIE = {
    { 831, 836, 837, 838, 840, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 832, 833, 834, 835, 839, 841 },
    289
};

/**
 * Voice lines of the U_FISHWIFE sound group.
 * @behavior Voice of chrs type 46 (Fishwife Mutant).
 */
ChrSounds soundgroup_U_FISHWIFE = {
    { 831, 836, 837, 838, 840, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 832, 833, 834, 835, 839, 841 },
    289
};

/**
 * Voice lines of the F_CHEERLEADER sound group.
 * @behavior Voice of chrs type 11 (Mary-Beth).
 */
ChrSounds soundgroup_F_CHEERLEADER = {
    { 843, 844, 845, 850, 846, 851, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 842, 846, 847, 848, 849, 851 },
    283
};

/**
 * Voice lines of the C_SIAMESE sound group.
 * @behavior Voice of chrs type 36 (Siamese Cyborg).
 */
ChrSounds soundgroup_C_SIAMESE = {
    { 852, 853, 854, 855, 856, 858, 862, 865, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 857, 859, 860, 861, 863, 864 },
    264
};

/**
 * Voice lines of the X_GINGER sound group.
 * @behavior Voice of chrs type 22 (Ginger).
 */
ChrSounds soundgroup_X_GINGER = {
    { 878, 879, 880, 881, 883, 884, 885, 886, 887, 888, 889, 895, 0, 0, 0, 0, 0, 0 },
    { 882, 890, 891, 892, 893, 894 },
    297
};

/**
 * Voice lines of the RED_ALIEN sound group.
 * @behavior Voice of chrs type 33 (Red Alien).
 */
ChrSounds soundgroup_RED_ALIEN = {
    { 866, 867, 870, 871, 873, 875, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 868, 869, 872, 874, 876, 877 },
    255
};

/**
 * Voice lines of the GREEN_ALIEN sound group.
 * @behavior Voice of chrs type 34 (Green Alien).
 */
ChrSounds soundgroup_GREEN_ALIEN = {
    { 1115, 1116, 1117, 1118, 1120, 1121, 1123, 1124, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1119, 1122, 1125, 1126, 1127, 1128 },
    255
};

/**
 * Voice lines of the A_PILLAR sound group.
 * @behavior Voice of chrs type 31 (Pillar Alien).
 */
ChrSounds soundgroup_A_PILLAR = {
    { 1202, 1203, 1204, 1205, 1206, 1207, 1208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1209, 1210, 1211, 1212, 1213, 1214 },
    286
};

/**
 * Voice lines of the M_PEEKABOO sound group.
 * @behavior Voice of chrs type 10 (Peekaboo Jones).
 */
ChrSounds soundgroup_M_PEEKABOO = {
    { 896, 898, 899, 901, 903, 905, 906, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 897, 900, 902, 904, 907, 908 },
    281
};

/**
 * Voice lines of the F_CLEANER sound group.
 * @behavior Voice of chrs type 17 (Olga Strom).
 */
ChrSounds soundgroup_F_CLEANER = {
    { 909, 911, 912, 913, 914, 915, 916, 917, 918, 919, 920, 921, 923, 0, 0, 0, 0, 0 },
    { 910, 922, 924, 925, 926, 927 },
    270
};

/**
 * Voice lines of the M_SWAT sound group.
 * @behavior Voice of chrs type 55 (Male Soldier).
 */
ChrSounds soundgroup_M_SWAT = {
    { 928, 929, 930, 931, 933, 935, 936, 937, 938, 939, 940, 941, 0, 0, 0, 0, 0, 0 },
    { 932, 933, 942, 943, 944, 945 },
    262
};

/**
 * Voice lines of the M_SWAT2 sound group.
 * @behavior Voice of chrs type 50 (Male SWAT).
 */
ChrSounds soundgroup_M_SWAT2 = {
    { 928, 929, 930, 931, 933, 935, 936, 937, 938, 939, 940, 941, 0, 0, 0, 0, 0, 0 },
    { 932, 933, 942, 943, 944, 945 },
    277
};

/**
 * Voice lines of the M_SWATMASK sound group.
 * @behavior Voice of chrs type 57 (Shock Trooper).
 */
ChrSounds soundgroup_M_SWATMASK = {
    { 928, 929, 930, 931, 933, 935, 936, 937, 938, 939, 940, 941, 0, 0, 0, 0, 0, 0 },
    { 932, 933, 942, 943, 944, 945 },
    262
};

/**
 * Voice lines of the M_SWATMASK2 sound group.
 * @behavior Voice of chrs type 51 (Gasmask SWAT).
 */
ChrSounds soundgroup_M_SWATMASK2 = {
    { 946, 947, 948, 949, 950, 952, 954, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 951, 953, 955, 956, 957, 958 },
    293
};

/**
 * Voice lines of the M_VEILMASK sound group.
 * @behavior Voice of chrs type 52 (Veiled SWAT).
 */
ChrSounds soundgroup_M_VEILMASK = {
    { 928, 929, 930, 931, 933, 935, 936, 937, 938, 939, 940, 941, 0, 0, 0, 0, 0, 0 },
    { 932, 933, 942, 943, 944, 945 },
    293
};

/**
 * Voice lines of the M_MILGAS sound group.
 * @behavior Voice of chrs type 56 (Gasmask Soldier).
 */
ChrSounds soundgroup_M_MILGAS = {
    { 946, 947, 948, 949, 950, 952, 954, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 951, 953, 955, 956, 957, 958 },
    258
};

/**
 * Voice lines of the M_SUITHOOD sound group.
 * @behavior Voice of chrs type 62 (Suit Hoodlum).
 */
ChrSounds soundgroup_M_SUITHOOD = {
    { 960, 961, 962, 964, 965, 966, 967, 968, 969, 970, 971, 0, 0, 0, 0, 0, 0, 0 },
    { 959, 963, 972, 973, 974, 975 },
    261
};

/**
 * Voice lines of the F_CYBORG sound group.
 * @behavior Voice of chrs type 35 (Female Cyborg).
 */
ChrSounds soundgroup_F_CYBORG = {
    { 976, 977, 979, 980, 981, 982, 983, 984, 985, 986, 988, 989, 0, 0, 0, 0, 0, 0 },
    { 978, 987, 990, 991, 992, 993 },
    288
};

/**
 * Voice lines of the M_CULTIST sound group.
 * @behavior Voice of chrs type 19 (Cultist).
 */
ChrSounds soundgroup_M_CULTIST = {
    { 995, 996, 997, 998, 999, 1000, 1001, 1003, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 994, 1002, 1004, 1005, 1006, 1007 },
    0
};

/**
 * Voice lines of the F_PRIESTESS sound group.
 * @behavior Voice of chrs type 26 (Priestess).
 */
ChrSounds soundgroup_F_PRIESTESS = {
    { 1008, 1009, 1010, 1011, 1013, 1015, 1016, 1017, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1013, 1014, 1018, 1019, 1020, 1021 },
    273
};

/**
 * Voice lines of the F_ALIEN sound group.
 * @behavior Voice of chrs type 30 (Female Alien).
 */
ChrSounds soundgroup_F_ALIEN = {
    { 1022, 1023, 1024, 1026, 1027, 1028, 1029, 1030, 1032, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1025, 1031, 1033, 1034, 1035, 1036 },
    295
};

/**
 * Voice lines of the M_ROBOT sound group.
 * @behavior Voice of chrs type 8 (R108).
 */
ChrSounds soundgroup_M_ROBOT = {
    { 1037, 1038, 1039, 1041, 1042, 1044, 1045, 1046, 1047, 1048, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1040, 1043, 1049, 1050, 1051, 1052 },
    263
};

/**
 * Voice lines of the M_CLEANER sound group.
 * @behavior Voice of chrs type 16 (Jacques Misere).
 */
ChrSounds soundgroup_M_CLEANER = {
    { 1053, 1054, 1055, 1056, 1057, 1058, 1059, 1060, 1063, 1064, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1061, 1062, 1065, 1066, 1067, 1068 },
    258
};

/**
 * Voice lines of the M_COOK sound group.
 * @behavior Voice of chrs type 63 (Chef).
 */
ChrSounds soundgroup_M_COOK = {
    { 1069, 1070, 1074, 1075, 1076, 1077, 1078, 1079, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1071, 1072, 1073, 1080, 1081, 1082 },
    259
};

/**
 * Voice lines of the X_ROBOFISH sound group.
 * @behavior Voice of chrs type 24 (Robofish).
 */
ChrSounds soundgroup_X_ROBOFISH = {
    { 1083, 1084, 1085, 1086, 1087, 1088, 1089, 1091, 1092, 1093, 1095, 1096, 0, 0, 0, 0, 0, 0 },
    { 1090, 1094, 1097, 1098, 1099, 1100 },
    267
};

/**
 * Voice lines of the A_FLOAT sound group.
 * @behavior Voice of chrs type 32 (Float Alien).
 */
ChrSounds soundgroup_A_FLOAT = {
    { 1101, 1102, 1103, 1106, 1107, 1108, 1109, 1110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1104, 1105, 1111, 1112, 1113, 1114 },
    300
};

/**
 * Voice lines of the M_HOOD sound group.
 * @behavior Voice of chrs type 18 (Malehood).
 */
ChrSounds soundgroup_M_HOOD = {
    { 1157, 1158, 1159, 1161, 1163, 1164, 1165, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1160, 1162, 1166, 1167, 1168, 1169 },
    266
};

/**
 * Voice lines of the M_SMARINE sound group.
 * @behavior Voice of chrs type 6 (Sebastian Photon).
 */
ChrSounds soundgroup_M_SMARINE = {
    { 1170, 1171, 1172, 1173, 1174, 1175, 1177, 1178, 1180, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1176, 1179, 1181, 1182, 1183, 1184 },
    265
};

/**
 * Voice lines of the M_SAILORBOY sound group.
 * @behavior Voice of the chrs unnamed type 25.
 */
ChrSounds soundgroup_M_SAILORBOY = {
    { 785, 786, 787, 788, 789, 790, 791, 792, 793, 798, 799, 0, 0, 0, 0, 0, 0, 0 },
    { 794, 795, 796, 797, 800, 801 },
    0
};

/**
 * Voice lines of the Z_SPLITTER1 sound group.
 * @behavior Voice of chrs type 69 (TimeSplitter).
 */
ChrSounds soundgroup_Z_SPLITTER1 = {
    { 1143, 1144, 1145, 1147, 1148, 1149, 1151, 1152, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1146, 1150, 1153, 1154, 1155, 1156 },
    296
};

/**
 * Voice lines of the Z_SPLITTER2 sound group.
 * @behavior Voice of chrs type 70 (TimeSplitter).
 */
ChrSounds soundgroup_Z_SPLITTER2 = {
    { 1143, 1144, 1145, 1147, 1148, 1149, 1151, 1152, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1146, 1150, 1153, 1154, 1155, 1156 },
    296
};

/**
 * Voice lines of the Z_SPLITTER3 sound group.
 * @behavior Voice of chrs type 71 (TimeSplitter).
 */
ChrSounds soundgroup_Z_SPLITTER3 = {
    { 1143, 1144, 1145, 1147, 1148, 1149, 1151, 1152, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1146, 1150, 1153, 1154, 1155, 1156 },
    290
};

/**
 * Voice lines of the Z_SPLITTER4 sound group.
 * @behavior Voice of chrs type 72 (TimeSplitter).
 */
ChrSounds soundgroup_Z_SPLITTER4 = {
    { 1143, 1144, 1145, 1147, 1148, 1149, 1151, 1152, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1146, 1150, 1153, 1154, 1155, 1156 },
    296
};

/**
 * Voice lines of the BLUEROBOT sound group.
 * @behavior Voice of chrs type 79 (BlueRobot).
 */
ChrSounds soundgroup_BLUEROBOT = {
    { 509, 511, 512, 513, 514, 515, 521, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 510, 516, 517, 518, 519, 520 },
    0
};

/**
 * Flinch sound of each character type.
 * @behavior Indexed by character type; anim.c plays the entry for the actor it animates.
 */
int flinchsfx[80] = {
    723, 1195, 544, 827, 457, 572, 1180, 426, 1048, 782, 906, 850, 500, 522, 477, 561, 1064, 923, 1165, 1003,
    711, 735, 895, 1138, 1096, 799, 1017, 491, 635, 450, 1032, 1208, 1110, 873, 1124, 989, 865, 756, 514, 799,
    693, 839, 645, 658, 658, 678, 839, 769, 657, 605, 941, 954, 941, 594, 581, 941, 954, 941, 594, 799, 804,
    804, 971, 1079, 658, 799, 799, 799, 799, 1152, 1152, 1152, 1152, 799, 799, 799, 799, 799, 799, 514
};

#ifdef VERSION_US_1_1
/**
 * Character name string "TimeSplitter".
 * @behavior Short name and name of chrs types 69, 70, 71, 72.
 */
const char chrTextTimeSplitter[] __attribute__((section(".rodata"))) = "TimeSplitter";
/**
 * Character name string "Skull Zombie".
 * @behavior Short name and name of chrs type 64.
 */
const char chrTextSkullZombie[] __attribute__((section(".rodata"))) = "Skull Zombie";
/**
 * Character name string "Chinese Chef".
 * @behavior Short name of chrs type 63.
 */
const char chrTextChineseChef[] __attribute__((section(".rodata"))) = "Chinese Chef";
/**
 * Character name string "Suit Hoodlum".
 * @behavior Short name and name of chrs type 62.
 */
const char chrTextSuitHoodlum[] __attribute__((section(".rodata"))) = "Suit Hoodlum";
/**
 * Character name string "Eyes Mummy".
 * @behavior Short name and name of chrs type 61.
 */
const char chrTextEyesMummy[] __attribute__((section(".rodata"))) = "Eyes Mummy";
/**
 * Character name string "Teeth Mummy".
 * @behavior Short name and name of chrs type 60.
 */
const char chrTextTeethMummy[] __attribute__((section(".rodata"))) = "Teeth Mummy";
/**
 * Character name string "Female Soldier".
 * @behavior Short name and name of chrs type 58.
 */
const char chrTextFemaleSoldier[] __attribute__((section(".rodata"))) = "Female Soldier";
/**
 * Character name string "Shock Trooper".
 * @behavior Short name and name of chrs type 57.
 */
const char chrTextShockTrooper[] __attribute__((section(".rodata"))) = "Shock Trooper";
/**
 * Character name string "Gasmask Soldier".
 * @behavior Short name and name of chrs type 56.
 */
const char chrTextGasmaskSoldier[] __attribute__((section(".rodata"))) = "Gasmask Soldier";
/**
 * Character name string "Male Soldier".
 * @behavior Short name and name of chrs type 55.
 */
const char chrTextMaleSoldier[] __attribute__((section(".rodata"))) = "Male Soldier";
/**
 * Character name string "Stewardess".
 * @behavior Name of chrs type 54.
 */
const char chrTextStewardess[] __attribute__((section(".rodata"))) = "Stewardess";
/**
 * Character name string "Spaceways Stewardess".
 * @behavior Short name of chrs type 54.
 */
const char chrTextSpacewaysStewardess[] __attribute__((section(".rodata"))) = "Spaceways Stewardess";
/**
 * Character name string "Female SWAT".
 * @behavior Short name and name of chrs type 53.
 */
const char chrTextFemaleSWAT[] __attribute__((section(".rodata"))) = "Female SWAT";
/**
 * Character name string "Veiled SWAT".
 * @behavior Short name and name of chrs type 52.
 */
const char chrTextVeiledSWAT[] __attribute__((section(".rodata"))) = "Veiled SWAT";
/**
 * Character name string "Gasmask SWAT".
 * @behavior Short name and name of chrs type 51.
 */
const char chrTextGasmaskSWAT[] __attribute__((section(".rodata"))) = "Gasmask SWAT";
/**
 * Character name string "Male SWAT".
 * @behavior Short name and name of chrs type 50.
 */
const char chrTextMaleSWAT[] __attribute__((section(".rodata"))) = "Male SWAT";
/**
 * Character name string "Priest Mutant".
 * @behavior Short name and name of chrs type 49.
 */
const char chrTextPriestMutant[] __attribute__((section(".rodata"))) = "Priest Mutant";
/**
 * Character name string "Overall Mutant".
 * @behavior Short name and name of chrs type 48.
 */
const char chrTextOverallMutant[] __attribute__((section(".rodata"))) = "Overall Mutant";
/**
 * Character name string "Insect Mutant".
 * @behavior Short name and name of chrs type 47.
 */
const char chrTextInsectMutant[] __attribute__((section(".rodata"))) = "Insect Mutant";
/**
 * Character name string "Fishwife Mutant".
 * @behavior Short name and name of chrs type 46.
 */
const char chrTextFishwifeMutant[] __attribute__((section(".rodata"))) = "Fishwife Mutant";
/**
 * Character name string "Hick Hyde".
 * @behavior Short name and name of chrs type 45.
 */
const char chrTextHickHyde[] __attribute__((section(".rodata"))) = "Hick Hyde";
/**
 * Character name string "Green Zombie".
 * @behavior Short name and name of chrs type 44.
 */
const char chrTextGreenZombie[] __attribute__((section(".rodata"))) = "Green Zombie";
/**
 * Character name string "Brown Zombie".
 * @behavior Short name and name of chrs type 43.
 */
const char chrTextBrownZombie[] __attribute__((section(".rodata"))) = "Brown Zombie";
/**
 * Character name string "Jacket Zombie".
 * @behavior Short name and name of chrs type 42.
 */
const char chrTextJacketZombie[] __attribute__((section(".rodata"))) = "Jacket Zombie";
/**
 * Character name string "Girl Zombie".
 * @behavior Short name and name of chrs type 41.
 */
const char chrTextGirlZombie[] __attribute__((section(".rodata"))) = "Girl Zombie";
/**
 * Character name string "Police Zombie".
 * @behavior Short name and name of chrs type 40.
 */
const char chrTextPoliceZombie[] __attribute__((section(".rodata"))) = "Police Zombie";
/**
 * Character name string "Badass Cyborg".
 * @behavior Short name and name of chrs type 38.
 */
const char chrTextBadassCyborg[] __attribute__((section(".rodata"))) = "Badass Cyborg";
/**
 * Character name string "Tuxedo Cyborg".
 * @behavior Short name and name of chrs type 37.
 */
const char chrTextTuxedoCyborg[] __attribute__((section(".rodata"))) = "Tuxedo Cyborg";
/**
 * Character name string "Siamese Cyborg".
 * @behavior Short name and name of chrs type 36.
 */
const char chrTextSiameseCyborg[] __attribute__((section(".rodata"))) = "Siamese Cyborg";
/**
 * Character name string "Female Cyborg".
 * @behavior Short name and name of chrs type 35.
 */
const char chrTextFemaleCyborg[] __attribute__((section(".rodata"))) = "Female Cyborg";
/**
 * Character name string "Green Alien".
 * @behavior Short name and name of chrs type 34.
 */
const char chrTextGreenAlien[] __attribute__((section(".rodata"))) = "Green Alien";
/**
 * Character name string "Red Alien".
 * @behavior Short name and name of chrs type 33.
 */
const char chrTextRedAlien[] __attribute__((section(".rodata"))) = "Red Alien";
/**
 * Character name string "Float Alien".
 * @behavior Short name and name of chrs type 32.
 */
const char chrTextFloatAlien[] __attribute__((section(".rodata"))) = "Float Alien";
/**
 * Character name string "Pillar Alien".
 * @behavior Short name and name of chrs type 31.
 */
const char chrTextPillarAlien[] __attribute__((section(".rodata"))) = "Pillar Alien";
/**
 * Character name string "Female Alien".
 * @behavior Short name and name of chrs type 30.
 */
const char chrTextFemaleAlien[] __attribute__((section(".rodata"))) = "Female Alien";
/**
 * Character name string "Chinese Waiter".
 * @behavior Short name of chrs type 28.
 */
const char chrTextChineseWaiter[] __attribute__((section(".rodata"))) = "Chinese Waiter";
/**
 * Character name string "Lumberjack".
 * @behavior Short name and name of chrs type 27.
 */
const char chrTextLumberjack[] __attribute__((section(".rodata"))) = "Lumberjack";
/**
 * Character name string "Priestess".
 * @behavior Short name and name of chrs type 26.
 */
const char chrTextPriestess[] __attribute__((section(".rodata"))) = "Priestess";
/**
 * Character name string "Robofish".
 * @behavior Short name and name of chrs type 24.
 */
const char chrTextRobofish[] __attribute__((section(".rodata"))) = "Robofish";
/**
 * Character name string "Fun-Bunny".
 * @behavior Name of chrs type 23.
 */
const char chrTextFunBunny[] __attribute__((section(".rodata"))) = "Fun-Bunny";
/**
 * Character name string "Farrah Fun-Bunny".
 * @behavior Short name of chrs type 23.
 */
const char chrTextFarrahFunBunny[] __attribute__((section(".rodata"))) = "Farrah Fun-Bunny";
/**
 * Character name string "Gingerbread Man".
 * @behavior Short name of chrs type 22.
 */
const char chrTextGingerbreadMan[] __attribute__((section(".rodata"))) = "Gingerbread Man";
/**
 * Character name string "Impersonator".
 * @behavior Name of chrs type 21.
 */
const char chrTextImpersonator[] __attribute__((section(".rodata"))) = "Impersonator";
/**
 * Character name string "The Impersonator".
 * @behavior Short name of chrs type 21.
 */
const char chrTextTheImpersonator[] __attribute__((section(".rodata"))) = "The Impersonator";
/**
 * Character name string "Duckman Drake".
 * @behavior Short name of chrs type 20.
 */
const char chrTextDuckmanDrake[] __attribute__((section(".rodata"))) = "Duckman Drake";
/**
 * Character name string "Malehood".
 * @behavior Short name and name of chrs type 18.
 */
const char chrTextMalehood[] __attribute__((section(".rodata"))) = "Malehood";
/**
 * Character name string "Olga Strom".
 * @behavior Short name and name of chrs type 17.
 */
const char chrTextOlgaStrom[] __attribute__((section(".rodata"))) = "Olga Strom";
/**
 * Character name string "Jacques Misere".
 * @behavior Short name and name of chrs type 16.
 */
const char chrTextJacquesMisere[] __attribute__((section(".rodata"))) = "Jacques Misere";
/**
 * Character name string "Dr Katje Nadir".
 * @behavior Short name and name of chrs type 15.
 */
const char chrTextDrKatjeNadir[] __attribute__((section(".rodata"))) = "Dr Katje Nadir";
/**
 * Character name string "Dr Seth Graven".
 * @behavior Short name and name of chrs type 14.
 */
const char chrTextDrSethGraven[] __attribute__((section(".rodata"))) = "Dr Seth Graven";
/**
 * Character name string "Lady Jayne".
 * @behavior Name of chrs type 13.
 */
const char chrTextLadyJayne[] __attribute__((section(".rodata"))) = "Lady Jayne";
/**
 * Character name string "Lady Jayne".
 * @behavior Short name of chrs type 13.
 */
const char chrTextLadyJayne2[] __attribute__((section(".rodata"))) = "Lady Jayne ";
/**
 * Character name string "Captain Ash".
 * @behavior Short name and name of chrs type 12.
 */
const char chrTextCaptainAsh[] __attribute__((section(".rodata"))) = "Captain Ash";
/**
 * Character name string "Mary-Beth".
 * @behavior Name of chrs type 11.
 */
const char chrTextMaryBeth[] __attribute__((section(".rodata"))) = "Mary-Beth";
/**
 * Character name string "Mary-Beth Casey".
 * @behavior Short name of chrs type 11.
 */
const char chrTextMaryBethCasey[] __attribute__((section(".rodata"))) = "Mary-Beth Casey";
/**
 * Character name string "Peekaboo Jones".
 * @behavior Short name and name of chrs type 10.
 */
const char chrTextPeekabooJones[] __attribute__((section(".rodata"))) = "Peekaboo Jones";
/**
 * Character name string "Angel Perez".
 * @behavior Short name and name of chrs type 7.
 */
const char chrTextAngelPerez[] __attribute__((section(".rodata"))) = "Angel Perez";
/**
 * Character name string "Sebastian Photon".
 * @behavior Short name and name of chrs type 6.
 */
const char chrTextSebastianPhoton[] __attribute__((section(".rodata"))) = "Sebastian Photon";
/**
 * Character name string "Chastity Detroit".
 * @behavior Short name and name of chrs type 5.
 */
const char chrTextChastityDetroit[] __attribute__((section(".rodata"))) = "Chastity Detroit";
/**
 * Character name string "Deacon Swain".
 * @behavior Short name and name of chrs type 4.
 */
const char chrTextDeaconSwain[] __attribute__((section(".rodata"))) = "Deacon Swain";
/**
 * Character name string "Ravelle Velvet".
 * @behavior Short name and name of chrs type 3.
 */
const char chrTextRavelleVelvet[] __attribute__((section(".rodata"))) = "Ravelle Velvet";
/**
 * Character name string "Fingers McKenzie".
 * @behavior Short name and name of chrs type 2.
 */
const char chrTextFingersMcKenzie[] __attribute__((section(".rodata"))) = "Fingers McKenzie";
/**
 * Character name string "Lt Malone".
 * @behavior Name of chrs type 1.
 */
const char chrTextLtMalone[] __attribute__((section(".rodata"))) = "Lt Malone";
/**
 * Character name string "Lt Christine Malone".
 * @behavior Short name of chrs type 1.
 */
const char chrTextLtChristineMalone[] __attribute__((section(".rodata"))) = "Lt Christine Malone";
/**
 * Character name string "Harry Tipper".
 * @behavior Name of chrs type 0.
 */
const char chrTextHarryTipper[] __attribute__((section(".rodata"))) = "Harry Tipper";
/**
 * Character name string "Det. Harry Tipper".
 * @behavior Short name of chrs type 0.
 */
const char chrTextDetHarryTipper[] __attribute__((section(".rodata"))) = "Det. Harry Tipper";
#endif
/**
 * Base of the character record table.
 * @behavior chrReset allocates it and chrEnd sets it to null.
 */
void *chrinfo __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_1_1
/**
 * Character name string "Chef".
 * @behavior Name of chrs type 63.
 */
const char chrTextChef[] __attribute__((section(".sdata"))) = "Chef";
/**
 * Character name string "Mr Big".
 * @behavior Short name and name of chrs type 29.
 */
const char chrTextMrBig[] __attribute__((section(".sdata"))) = "Mr Big";
/**
 * Character name string "Waiter".
 * @behavior Name of chrs type 28.
 */
const char chrTextWaiter[] __attribute__((section(".sdata"))) = "Waiter";
/**
 * Character name string "-".
 * @behavior Short name and name of chrs types 25, 39, 59, 65, 66, 67, 68, 73, 74, 75, 76, 77, 78.
 */
const char chrTextDash[] __attribute__((section(".sdata"))) = "-";
/**
 * Character name string "Ginger".
 * @behavior Name of chrs type 22.
 */
const char chrTextGinger[] __attribute__((section(".sdata"))) = "Ginger";
/**
 * Character name string "Duckman".
 * @behavior Name of chrs type 20.
 */
const char chrTextDuckman[] __attribute__((section(".sdata"))) = "Duckman";
/**
 * Character name string "Cultist".
 * @behavior Short name and name of chrs type 19.
 */
const char chrTextCultist[] __attribute__((section(".sdata"))) = "Cultist";
/**
 * Character name string "Gretel".
 * @behavior Short name and name of chrs type 9.
 */
const char chrTextGretel[] __attribute__((section(".sdata"))) = "Gretel";
/**
 * Character name string "R108".
 * @behavior Short name and name of chrs type 8.
 */
const char chrTextR108[] __attribute__((section(".sdata"))) = "R108";
#endif
/* The first fields of a chrs entry: the two name text ids, or in US 1.1 the two name strings. */
#ifdef VERSION_US_1_1
#define CHR_NAMES(shortId, id, shortText, text) shortText, text
#else
#define CHR_NAMES(shortId, id, shortText, text) shortId, id
#endif
/**
 * Character type table: name ids, voice lines, models, body size and scale of each type.
 * @behavior Indexed by character type. chrNew, chrPreload and chrGetScale read it. US 1.1 stores name string
 *     pointers in the first two words.
 */
ChrDef chrs[80] = {
    /* 0: Harry Tipper */
    { CHR_NAMES(32, 33, chrTextDetHarryTipper, chrTextHarryTipper), (int)&soundgroup_M_COP, 0, 80, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 1: Lt Malone */
    { CHR_NAMES(34, 35, chrTextLtChristineMalone, chrTextLtMalone), (int)&soundgroup_F_COP, 1, 81, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 2: Fingers McKenzie */
    { CHR_NAMES(36, 36, chrTextFingersMcKenzie, chrTextFingersMcKenzie), (int)&soundgroup_M_RESDOG, 2, 82, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 3: Ravelle Velvet */
    { CHR_NAMES(37, 37, chrTextRavelleVelvet, chrTextRavelleVelvet), (int)&soundgroup_F_RESDOG, 3, 83, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 4: Deacon Swain */
    { CHR_NAMES(38, 38, chrTextDeaconSwain, chrTextDeaconSwain), (int)&soundgroup_M_FUTCOP, 4, 84, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 5: Chastity Detroit */
    { CHR_NAMES(39, 39, chrTextChastityDetroit, chrTextChastityDetroit), (int)&soundgroup_F_FUTCOP, 5, 85, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 6: Sebastian Photon */
    { CHR_NAMES(40, 40, chrTextSebastianPhoton, chrTextSebastianPhoton), (int)&soundgroup_M_SMARINE, 6, 86, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 7: Angel Perez */
    { CHR_NAMES(41, 41, chrTextAngelPerez, chrTextAngelPerez), (int)&soundgroup_F_ANGEL, 7, 87, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 8: R108 */
    { CHR_NAMES(42, 42, chrTextR108, chrTextR108), (int)&soundgroup_M_ROBOT, 8, 88, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 9: Gretel */
    { CHR_NAMES(43, 43, chrTextGretel, chrTextGretel), (int)&soundgroup_F_ROBOT, 9, 89, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 10: Peekaboo Jones */
    { CHR_NAMES(44, 44, chrTextPeekabooJones, chrTextPeekabooJones), (int)&soundgroup_M_PEEKABOO, 10, 90, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 11: Mary-Beth */
    { CHR_NAMES(45, 46, chrTextMaryBethCasey, chrTextMaryBeth), (int)&soundgroup_F_CHEERLEADER, 11, 91, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 12: Captain Ash */
    { CHR_NAMES(47, 47, chrTextCaptainAsh, chrTextCaptainAsh), (int)&soundgroup_M_CAPT_ASH, 12, 92, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 13: Lady Jayne */
    { CHR_NAMES(48, 48, chrTextLadyJayne2, chrTextLadyJayne), (int)&soundgroup_F_LADYJAYNE, 13, 93, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 14: Dr Seth Graven */
    { CHR_NAMES(49, 49, chrTextDrSethGraven, chrTextDrSethGraven), (int)&soundgroup_M_GRAVEN, 14, 94, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 15: Dr Katje Nadir */
    { CHR_NAMES(50, 50, chrTextDrKatjeNadir, chrTextDrKatjeNadir), (int)&soundgroup_F_SCIENTIST, 15, 95, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 16: Jacques Misere */
    { CHR_NAMES(51, 51, chrTextJacquesMisere, chrTextJacquesMisere), (int)&soundgroup_M_CLEANER, 16, 96, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 17: Olga Strom */
    { CHR_NAMES(52, 52, chrTextOlgaStrom, chrTextOlgaStrom), (int)&soundgroup_F_CLEANER, 17, 97, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 18: Malehood */
    { CHR_NAMES(53, 53, chrTextMalehood, chrTextMalehood), (int)&soundgroup_M_HOOD, 18, 98, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 19: Cultist */
    { CHR_NAMES(54, 54, chrTextCultist, chrTextCultist), (int)&soundgroup_M_CULTIST, 19, 99, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 20: Duckman */
    { CHR_NAMES(55, 56, chrTextDuckmanDrake, chrTextDuckman), (int)&soundgroup_X_DUCKMAN, 20, 100, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 21: Impersonator */
    { CHR_NAMES(57, 58, chrTextTheImpersonator, chrTextImpersonator), (int)&soundgroup_X_IMPERSONATOR, 21, 101, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 22: Ginger */
    { CHR_NAMES(59, 60, chrTextGingerbreadMan, chrTextGinger), (int)&soundgroup_X_GINGER, 22, 102, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 23: Fun-Bunny */
    { CHR_NAMES(61, 62, chrTextFarrahFunBunny, chrTextFunBunny), (int)&soundgroup_X_BUNNYGIRL, 23, 103, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 24: Robofish */
    { CHR_NAMES(63, 63, chrTextRobofish, chrTextRobofish), (int)&soundgroup_X_ROBOFISH, 24, 104, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 0.65f },
    /* 25: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_M_SAILORBOY, 25, 105, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 26: Priestess */
    { CHR_NAMES(65, 65, chrTextPriestess, chrTextPriestess), (int)&soundgroup_F_PRIESTESS, 26, 106, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 27: Lumberjack */
    { CHR_NAMES(66, 66, chrTextLumberjack, chrTextLumberjack), (int)&soundgroup_M_LUMBERJACK, 27, 107, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 28: Waiter */
    { CHR_NAMES(67, 68, chrTextChineseWaiter, chrTextWaiter), (int)&soundgroup_M_WAITER, 28, 108, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 29: Mr Big */
    { CHR_NAMES(69, 69, chrTextMrBig, chrTextMrBig), (int)&soundgroup_M_MRBIG, 29, 109, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 30: Female Alien */
    { CHR_NAMES(70, 70, chrTextFemaleAlien, chrTextFemaleAlien), (int)&soundgroup_F_ALIEN, 30, 110, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 31: Pillar Alien */
    { CHR_NAMES(71, 71, chrTextPillarAlien, chrTextPillarAlien), (int)&soundgroup_A_PILLAR, 31, 111, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 32: Float Alien */
    { CHR_NAMES(72, 72, chrTextFloatAlien, chrTextFloatAlien), (int)&soundgroup_A_FLOAT, 32, 112, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 33: Red Alien */
    { CHR_NAMES(73, 73, chrTextRedAlien, chrTextRedAlien), (int)&soundgroup_RED_ALIEN, 33, 113, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 34: Green Alien */
    { CHR_NAMES(74, 74, chrTextGreenAlien, chrTextGreenAlien), (int)&soundgroup_GREEN_ALIEN, 34, 114, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 35: Female Cyborg */
    { CHR_NAMES(75, 75, chrTextFemaleCyborg, chrTextFemaleCyborg), (int)&soundgroup_F_CYBORG, 35, 115, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 36: Siamese Cyborg */
    { CHR_NAMES(76, 76, chrTextSiameseCyborg, chrTextSiameseCyborg), (int)&soundgroup_C_SIAMESE, 36, 116, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 37: Tuxedo Cyborg */
    { CHR_NAMES(77, 77, chrTextTuxedoCyborg, chrTextTuxedoCyborg), (int)&soundgroup_C_TUXEDO, 37, 117, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 38: Badass Cyborg */
    { CHR_NAMES(78, 78, chrTextBadassCyborg, chrTextBadassCyborg), (int)&soundgroup_C_BADASS, 38, 118, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 39: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 39, 119, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 40: Police Zombie */
    { CHR_NAMES(79, 79, chrTextPoliceZombie, chrTextPoliceZombie), (int)&soundgroup_Z_POLICE, 40, 120, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 41: Girl Zombie */
    { CHR_NAMES(80, 80, chrTextGirlZombie, chrTextGirlZombie), (int)&soundgroup_F_ZOMBIE, 41, 121, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 42: Jacket Zombie */
    { CHR_NAMES(81, 81, chrTextJacketZombie, chrTextJacketZombie), (int)&soundgroup_Z_JACKET, 42, 122, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 43: Brown Zombie */
    { CHR_NAMES(82, 82, chrTextBrownZombie, chrTextBrownZombie), (int)&soundgroup_Z_BROWN, 43, 123, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 44: Green Zombie */
    { CHR_NAMES(83, 83, chrTextGreenZombie, chrTextGreenZombie), (int)&soundgroup_Z_GREEN, 44, 124, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 45: Hick Hyde */
    { CHR_NAMES(84, 84, chrTextHickHyde, chrTextHickHyde), (int)&soundgroup_U_HICK, 45, 125, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 46: Fishwife Mutant */
    { CHR_NAMES(85, 85, chrTextFishwifeMutant, chrTextFishwifeMutant), (int)&soundgroup_U_FISHWIFE, 46, 126, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 47: Insect Mutant */
    { CHR_NAMES(86, 86, chrTextInsectMutant, chrTextInsectMutant), (int)&soundgroup_U_INSECT, 47, 127, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 48: Overall Mutant */
    { CHR_NAMES(87, 87, chrTextOverallMutant, chrTextOverallMutant), (int)&soundgroup_U_OVERALL, 48, 128, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 49: Priest Mutant */
    { CHR_NAMES(88, 88, chrTextPriestMutant, chrTextPriestMutant), (int)&soundgroup_U_PRIEST, 49, 129, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 50: Male SWAT */
    { CHR_NAMES(89, 89, chrTextMaleSWAT, chrTextMaleSWAT), (int)&soundgroup_M_SWAT2, 50, 130, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 51: Gasmask SWAT */
    { CHR_NAMES(90, 90, chrTextGasmaskSWAT, chrTextGasmaskSWAT), (int)&soundgroup_M_SWATMASK2, 51, 131, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 52: Veiled SWAT */
    { CHR_NAMES(91, 91, chrTextVeiledSWAT, chrTextVeiledSWAT), (int)&soundgroup_M_VEILMASK, 52, 132, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 53: Female SWAT */
    { CHR_NAMES(92, 92, chrTextFemaleSWAT, chrTextFemaleSWAT), (int)&soundgroup_F_SWAT2, 53, 133, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 54: Stewardess */
    { CHR_NAMES(93, 94, chrTextSpacewaysStewardess, chrTextStewardess), (int)&soundgroup_F_STEWARDESS, 54, 134, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 55: Male Soldier */
    { CHR_NAMES(95, 95, chrTextMaleSoldier, chrTextMaleSoldier), (int)&soundgroup_M_SWAT, 55, 135, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 56: Gasmask Soldier */
    { CHR_NAMES(96, 96, chrTextGasmaskSoldier, chrTextGasmaskSoldier), (int)&soundgroup_M_MILGAS, 56, 136, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 57: Shock Trooper */
    { CHR_NAMES(97, 97, chrTextShockTrooper, chrTextShockTrooper), (int)&soundgroup_M_SWATMASK, 57, 137, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 58: Female Soldier */
    { CHR_NAMES(98, 98, chrTextFemaleSoldier, chrTextFemaleSoldier), (int)&soundgroup_F_SWAT, 58, 138, 1, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 59: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 59, 139, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 60: Teeth Mummy */
    { CHR_NAMES(99, 99, chrTextTeethMummy, chrTextTeethMummy), (int)&soundgroup_Z_TEETHMUMMY, 60, 140, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 61: Eyes Mummy */
    { CHR_NAMES(100, 100, chrTextEyesMummy, chrTextEyesMummy), (int)&soundgroup_Z_EYESMUMMY, 61, 141, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 62: Suit Hoodlum */
    { CHR_NAMES(101, 101, chrTextSuitHoodlum, chrTextSuitHoodlum), (int)&soundgroup_M_SUITHOOD, 62, 142, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 63: Chef */
    { CHR_NAMES(102, 103, chrTextChineseChef, chrTextChef), (int)&soundgroup_M_COOK, 63, 143, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 64: Skull Zombie */
    { CHR_NAMES(104, 104, chrTextSkullZombie, chrTextSkullZombie), (int)&soundgroup_Z_SKULL2, 64, 144, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 65: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 65, 145, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 66: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 66, 146, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 67: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 67, 147, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 68: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 68, 148, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 69: TimeSplitter */
    { CHR_NAMES(105, 105, chrTextTimeSplitter, chrTextTimeSplitter), (int)&soundgroup_Z_SPLITTER1, 69, 149, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 70: TimeSplitter */
    { CHR_NAMES(105, 105, chrTextTimeSplitter, chrTextTimeSplitter), (int)&soundgroup_Z_SPLITTER2, 70, 150, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 71: TimeSplitter */
    { CHR_NAMES(105, 105, chrTextTimeSplitter, chrTextTimeSplitter), (int)&soundgroup_Z_SPLITTER3, 71, 151, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 72: TimeSplitter */
    { CHR_NAMES(105, 105, chrTextTimeSplitter, chrTextTimeSplitter), (int)&soundgroup_Z_SPLITTER4, 72, 152, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 73: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 73, 153, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 74: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 74, 154, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 75: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 75, 155, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 76: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 76, 156, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 77: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 77, 157, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 78: - */
    { CHR_NAMES(64, 64, chrTextDash, chrTextDash), (int)&soundgroup_defaultmale, 78, 158, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
    /* 79: BlueRobot */
    { CHR_NAMES(106, 106, chrTextBlueRobot, chrTextBlueRobot), (int)&soundgroup_BLUEROBOT, 79, -1, 0, 1.8f, 1.0f, 0.1f, 0.5f, 1.0f, 1.05f },
};
/**
 * Part struck by the accepted hit.
 * @behavior Written by chrConfirmLastHitPart and chrSetLastHitPart.
 */
static int s_LastHitPart __attribute__((section(".sdata"))) = 0;
/**
 * Part found by the latest hit test.
 * @behavior The line and swipe tests write it; chrConfirmLastHitPart accepts it.
 */
static int s_PossibleLastHitPart __attribute__((section(".sdata"))) = 0;
/* The float limits from fbbMax to respawnMax are packed 4 bytes apart and loaded with absolute addresses. A C
   scalar is loaded through gp and a C array is aligned to 8, so the run stays assembled from the ROM dump. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/chr/chr.c.0/sdata.0058_0084.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/sdata.000c_0038.s\"");
#endif
#ifdef VERSION_US_2_0
const float bulletMaxDistance[] __attribute__((section(".sdata"))) = { 3.402823466e38f };
#endif

void chrReset(void);
/**
 * Clears every slot of the character table for a fresh or restarted level.
 * @behavior Zeroes chrinfo for 4 records of 4624 bytes when lvlevelnum is 102, otherwise 108
 *     records.
 * @hazard chrinfo MUST already be allocated by chrReset with the same level number.
 */
void chrRestart(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    memset(chrinfo, 0, n * sizeof(CnChr));
}
/**
 * Allocates the character table for the level and clears it.
 * @behavior Stores a memAlloc block of 4 (lvlevelnum 102) or 108 records of 4624 bytes in chrinfo,
 *     then calls chrRestart.
 */
void chrReset(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    chrinfo = memAlloc(n * sizeof(CnChr), 1);
    chrRestart();
}
/**
 * Forgets the character table when the level is left for good.
 * @behavior Sets chrinfo to null unless restart is nonzero. Does not free the block itself.
 */
void chrEnd(void) {
    if (!restart) {
        chrinfo = 0;
    }
}

/**
 * Accepts the part found by the latest hit test as the real hit.
 * @behavior Copies s_PossibleLastHitPart into s_LastHitPart.
 */
void chrConfirmLastHitPart(void) {
    s_LastHitPart = s_PossibleLastHitPart;
}

/**
 * Reports which model part the accepted hit struck.
 * @behavior Reads s_LastHitPart. No side effects.
 * @return The part index held in s_LastHitPart.
 */
int chrGetLastHitPart(void) {
    return s_LastHitPart;
}

/**
 * Records the model part that was struck, bypassing the confirm step.
 * @behavior Writes s_LastHitPart.
 * @param part Model part index.
 */
void chrSetLastHitPart(int part) {
    s_LastHitPart = part;
}


float sqrtf(float x);
float atan2f(float y, float x);

/**
 * Carries a character along with the moving floor it stands on.
 * @behavior Does nothing without a floor. For a floor with id 310 whose stamp counter differs from
 *     the character's nonzero stamp, re-projects x and z from the floor's previous motion segment
 *     onto its current one and adds the segment turn to yaw. Otherwise adds the floor's x, z and
 *     yaw change since last frame. Height is unchanged.
 * @param index Character table index. Not range checked.
 * @param[in,out] pos Position x, y, z. Only x and z change.
 * @param[in,out] yaw Facing angle in degrees.
 * @hazard The segment path divides by the previous segment length, which MUST NOT be zero.
 */
void chrAddFloorMoveToPos(int index, float *pos, float *yaw) {
    CnChr *chr = &((CnChr *)chrinfo)[index];
    Prop *floor = chr->floor;
    if (floor) {
        if (chr->stamp && floor->id == 310 && chr->stamp != *(int *)floor->floorList) {
            float a[2], b[2], old[2], c[2], d[2], cur[2], offset[2];
            float *prev = (float *)((CarData *)floor->door)->previousTrail;
            float *now = (float *)((CarData *)floor->door)->trail;
            float length, along, side, px, pz;
            a[0] = prev[0];
            a[1] = prev[2];
            b[0] = prev[3];
            b[1] = prev[5];
            c[0] = now[0];
            c[1] = now[2];
            d[0] = now[3];
            d[1] = now[5];
            old[0] = a[0] - b[0];
            old[1] = a[1] - b[1];
            length = sqrtf(old[0] * old[0] + old[1] * old[1]);
            px = pos[0];
            pz = pos[2];
            old[0] /= length;
            old[1] /= length;
            cur[0] = (c[0] - d[0]) / length;
            cur[1] = (c[1] - d[1]) / length;
            along = (px - b[0]) * old[0] + (pz - b[1]) * old[1];
            offset[0] = px - b[0] - along * old[0];
            offset[1] = pz - b[1] - along * old[1];
            side = sqrtf(offset[0] * offset[0] + offset[1] * offset[1]);
            if (old[1] * (pos[0] - b[0]) - old[0] * (pos[2] - b[1]) < 0.0f) side = -side;
            /* Keep the previous anchor live through the side test. */
            __asm__("" : : "f"(b[0]), "f"(b[1]));
            pos[0] = d[0] + along * cur[0] + side * cur[1];
            pos[2] = d[1] + along * cur[1] - side * cur[0];
            *yaw += (atan2f(cur[0], cur[1]) - atan2f(old[0], old[1])) * 180.0f / 3.14159265f;
        } else {
            pos[0] += floor->pos[0] - floor->previousPos[0];
            pos[2] += floor->pos[2] - floor->previousPos[2];
            *yaw += floor->yaw - floor->previousYaw;
        }
    }
}


/**
 * One vertex run of the geometry of a character part.
 * @behavior The bounds code reads runs in order until end is negative, taking count vertices from index start.
 */
typedef struct {
    /** Not read here. */
    int pad0, stripIndex, pad8;
    /** Index of the first vertex of the run. */
    int start;
    /** Number of vertices in the run. */
    int count;
    /** Negative on the entry that ends the list. */
    int end;
} BbGeom;

/**
 * Header of a character model as the bone bounds code reads it.
 * @behavior The part records sit directly below this header in memory, numparts of them at 80 bytes each.
 */
typedef struct {
    /** Number of parts in the model. */
    int numparts;
} BbModel;

/**
 * A posed character: its model and the matrix of each bone.
 * @behavior Read only by findBestBonePos.
 */
typedef struct {
    /** Model header of the character. */
    BbModel *model;
    /** Bone matrices, indexed by the matrix index of a part. */
    float (*mtx)[16];
} BbOb;

void matrixVecMul(void *m, float *v);
void matrixRotX(float (*m)[4], float ang);
void matrixRotZ(float (*m)[4], float ang);
void sceVu0InversMatrix(void *dst, void *src);

/**
 * Builds an axis line for a model part: parallel to a given bone direction and passing through the
 * middle of the part's vertex box.
 * @behavior Transforms the part's vertices by their bone matrices into a frame whose Y axis is p1
 *     - p0, takes the bounding box, and writes the two points of its central Y line at local y 0
 *     and 1 back in bone-matrix space. Only outA and outB are written.
 * @param ob Model and bone matrices.
 * @param idx Part index. Not range checked.
 * @param p0 Start of the reference bone segment.
 * @param p1 End of the reference bone segment. Only the direction p1 - p0 is used.
 * @param[out] outA Point on the axis at local y 0.
 * @param[out] outB Point on the axis at local y 1.
 * @hazard A part with no geometry leaves the box uninitialised, so the outputs are garbage. Vertex
 *     selector 0 or 1 needs a parent or child part.
 */
void findBestBonePos(BbOb *ob, int idx, float *p0, float *p1, float *outA, float *outB) {
    BbModel *model = ob->model;
    ModelPart *parts = (ModelPart *)model - model->numparts;
    ModelPart *part = &parts[idx];
    ModelPart *parent;
    ModelPart *child;
    BbGeom *g;
    float min[3];
    float max[3];
    float mtxA[4][4];
    float mtxB[4][4];
    float center[3];
    float mtxC[4][4];
    float d[3];
    float tmp[3];
    float *v;
    unsigned char *fl;
    int i;
    float ang;
    ModelVerts *s;
    if (part->parent >= 0) {
        parent = &parts[part->parent];
    } else {
        parent = 0;
    }
    if (part->child >= 0) {
        child = &parts[part->child];
    } else {
        child = 0;
    }
    g = part->geom;
    s = &part->sub;
    if (g != 0) {
        min[2] = fbbMax[0];
        min[1] = fbbMax[0];
        min[0] = fbbMax[0];
        max[2] = fbbMin[0];
        max[1] = fbbMin[0];
        max[0] = fbbMin[0];
        d[0] = p1[0] - p0[0];
        d[1] = p1[1] - p0[1];
        d[2] = p1[2] - p0[2];
        ang = atan2f(d[2], d[1]);
        matrixRotX(mtxA, -ang);
        matrixVecMul(mtxA, d);
        ang = atan2f(d[0], d[1]);
        matrixRotZ(mtxB, ang);
        for (; g->end >= 0; g++) {
            v = s->verts + g->start * 3;
            fl = s->flags + g->start * 4;
            for (i = 0; i < g->count; i++, v += 3, fl += 4) {
                tmp[0] = v[0];
                tmp[1] = v[1];
                tmp[2] = v[2];
                if (part->type == 0) {
                    matrixVecMul(ob->mtx[part->mtxidx], tmp);
                } else {
                    switch (fl[0]) {
                    case 0:
                        matrixVecMul(ob->mtx[parent->mtxidx], tmp);
                        break;
                    case 1:
                        matrixVecMul(ob->mtx[child->mtxidx], tmp);
                        break;
                    case 2:
                        matrixVecMul(ob->mtx[part->mtxidx], tmp);
                        break;
                    }
                }
                matrixVecMul(mtxA, tmp);
                matrixVecMul(mtxB, tmp);
                if (tmp[0] < min[0]) {
                    min[0] = tmp[0];
                }
                if (tmp[1] < min[1]) {
                    min[1] = tmp[1];
                }
                if (tmp[2] < min[2]) {
                    min[2] = tmp[2];
                }
                if (max[0] < tmp[0]) {
                    max[0] = tmp[0];
                }
                if (max[1] < tmp[1]) {
                    max[1] = tmp[1];
                }
                if (max[2] < tmp[2]) {
                    max[2] = tmp[2];
                }
            }
        }
    }
    center[0] = min[0] + (max[0] - min[0]) * 0.5f;
    center[1] = min[1] + (max[1] - min[1]) * 0.5f;
    center[2] = min[2] + (max[2] - min[2]) * 0.5f;
    outB[0] = center[0];
    outA[0] = center[0];
    outA[1] = 0.0f;
    outB[1] = 1.0f;
    outB[2] = center[2];
    outA[2] = center[2];
    sceVu0InversMatrix(mtxC, mtxB);
    matrixVecMul(mtxC, outA);
    matrixVecMul(mtxC, outB);
    sceVu0InversMatrix(mtxC, mtxA);
    matrixVecMul(mtxC, outA);
    matrixVecMul(mtxC, outB);
}


/**
 * One vertex run of the geometry of a character part.
 * @behavior The bounds code reads runs in order until end is negative, taking count vertices from index start.
 */
typedef struct {
    /** Not read here. */
    int pad0, stripIndex, pad8;
    /** Index of the first vertex of the run. */
    int start;
    /** Number of vertices in the run. */
    int count;
    /** Negative on the entry that ends the list. */
    int end;
} FpGeom;


void matrixVecMul(void *m, float *v);

/**
 * Finds the middle of the bounding box of a model part as posed by its bones.
 * @behavior Transforms every vertex of the part by its own, parent or child bone matrix and writes
 *     the box midpoint to out. No other side effects.
 * @param ob Model and bone matrices.
 * @param idx Part index. Not range checked.
 * @param[out] out Midpoint in the space of the bone matrices.
 * @hazard A part with no geometry leaves the box uninitialised. Vertex selector 0 or 1 needs a
 *     parent or child part.
 */
void findPartCenterPos(FpOb *ob, int idx, float *out) {
    FpModel *model = ob->model;
    ModelPart *parts = (ModelPart *)model - model->numparts;
    ModelPart *part = &parts[idx];
    ModelPart *parent;
    ModelPart *child;
    FpGeom *g;
    float min[3];
    float max[3];
    float tmp[3];
    float *v;
    unsigned char *fl;
    int i;
    ModelVerts *s;
    if (part->parent >= 0) {
        parent = &parts[part->parent];
    } else {
        parent = 0;
    }
    if (part->child >= 0) {
        child = &parts[part->child];
    } else {
        child = 0;
    }
    g = part->geom;
    s = &part->sub;
    if (g != 0) {
        min[2] = fpcMax[0];
        min[1] = fpcMax[0];
        min[0] = fpcMax[0];
        max[2] = fpcMin[0];
        max[1] = fpcMin[0];
        max[0] = fpcMin[0];
        for (; g->end >= 0; g++) {
            v = s->verts + g->start * 3;
            fl = s->flags + g->start * 4;
            for (i = 0; i < g->count; i++, v += 3, fl += 4) {
                tmp[0] = v[0];
                tmp[1] = v[1];
                tmp[2] = v[2];
                if (part->type == 0) {
                    matrixVecMul(ob->mtx[part->mtxidx], tmp);
                } else {
                    switch (fl[0]) {
                    case 0:
                        matrixVecMul(ob->mtx[parent->mtxidx], tmp);
                        break;
                    case 1:
                        matrixVecMul(ob->mtx[child->mtxidx], tmp);
                        break;
                    case 2:
                        matrixVecMul(ob->mtx[part->mtxidx], tmp);
                        break;
                    }
                }
                if (tmp[0] < min[0]) {
                    min[0] = tmp[0];
                }
                if (tmp[1] < min[1]) {
                    min[1] = tmp[1];
                }
                if (tmp[2] < min[2]) {
                    min[2] = tmp[2];
                }
                if (max[0] < tmp[0]) {
                    max[0] = tmp[0];
                }
                if (max[1] < tmp[1]) {
                    max[1] = tmp[1];
                }
                if (max[2] < tmp[2]) {
                    max[2] = tmp[2];
                }
            }
        }
    }
    out[0] = min[0] + (max[0] - min[0]) * 0.5f;
    out[1] = min[1] + (max[1] - min[1]) * 0.5f;
    out[2] = min[2] + (max[2] - min[2]) * 0.5f;
}


#define BOUNDS_COPY(dst, src) \
    (dst)[0] = (src)[0]; \
    (dst)[1] = (src)[1]; \
    (dst)[2] = (src)[2]
#define BOUNDS_CHILD(p) ((p)->child >= 0 ? &parts[(p)->child] : 0)
#define BOUNDS_ABS(x) ((x) >= 0.0f ? (x) : -(x))

/* The EE compiler orders the spilled part index and vector pointers
   differently. Pair their loads and stores within this function only. */
#define BOUNDS_SLOT(from, to) \
    ".ifc \\addr," #from "($sp)\n\\op \\reg," #to "($sp)\n" \
    "boundsSlots \\op\n.exitm\n.endif\n"
__asm__(".set boundsMinT, PrintDebug - 8\n.set boundsMaxT, PrintDebug - 4\n"
        ".macro boundsSlots op\n.macro \\op reg,addr\n.purgem \\op\n"
        BOUNDS_SLOT(532, 536) BOUNDS_SLOT(536, 540) BOUNDS_SLOT(540, 544) BOUNDS_SLOT(544, 532)
        BOUNDS_SLOT(548, 552) BOUNDS_SLOT(552, 560) BOUNDS_SLOT(556, 548)
        BOUNDS_SLOT(560, 564) BOUNDS_SLOT(564, 568) BOUNDS_SLOT(568, 556)
        "\\op \\reg,\\addr\nboundsSlots \\op\n.endm\n.endm\nboundsSlots sw\nboundsSlots lw");
#undef BOUNDS_SLOT
/**
 * Derives the hit shapes of every model part and the overall bounding cube of a character.
 * @behavior For each part writes chr->parts: a sphere (kind 1) when no second bone is found, else
 *     a capsule (kind 2) along the tighter of up to two bone axes, stored in the space of the bone
 *     that owns most vertices. Then sets chr->min and chr->max to a cube around all vertices, half
 *     side the largest half extent plus 0.1.
 * @param[in,out] chr Character record with its prop and model already set up.
 * @note A part without geometry only gets its kind. Its bone, radius and points are left as they
 *     were.
 * @hazard Part types outside 0 to 3 leave the bone list uninitialised. Types 1 to 3 require both a
 *     parent and a child part.
 */
void initialiseChrBoundingBoxData(ChrBounds *chr) {
    int i;
    FpOb *ob = (FpOb *)chr->prop->ob;
    FpModel *model = ob->model;
    ModelPart *parts = (ModelPart *)model - model->numparts;
    float min[3] = {3.402823466e38f, 3.402823466e38f, 3.402823466e38f};
    float max[3] = {-3.402823466e38f, -3.402823466e38f, -3.402823466e38f};
    float center[3];
    float radius = 0.0f;
    int j, k, n;

    for (i = 0; i < model->numparts; i++) {
        ModelPart *part = &parts[i];
        ChrHitShape *shape;
        FpGeom *g;
        ModelPart *parent, *child;
        ModelVerts *sub;
        int bones[3];
        float start[2][3], end[2][3], origin[3];
        float *verts;
        unsigned char *flags;
        if (part->parent >= 0) parent = &parts[part->parent];
        else parent = 0;
        if (part->child >= 0) child = &parts[part->child];
        else child = 0;
        shape = &chr->parts[i];
        g = part->geom;
        sub = &part->sub;
        switch (part->type) {
        case 0: {
            ModelPart *next = child;
            bones[0] = part->mtxidx;
            bones[1] = -1;
            bones[2] = -1;
            while (next) {
                if (next->type == 0) {
                    bones[1] = next->mtxidx;
                    break;
                }
                next = BOUNDS_CHILD(next);
            }
            break;
        }
        case 1:
        case 2:
        case 3: {
            ModelPart *next = BOUNDS_CHILD(child);
            bones[0] = parent->mtxidx;
            bones[1] = child->mtxidx;
            bones[2] = -1;
            while (next) {
                if (next->type == 0) {
                    bones[2] = next->mtxidx;
                    break;
                }
                next = BOUNDS_CHILD(next);
            }
            break;
        }
        }
        if (bones[1] < 0) {
            shape->kind = 1;
            findPartCenterPos(ob, i, origin);
        } else {
            int j;
            shape->kind = 2;
            for (j = 0; j < 2; j++) {
                if (bones[j] >= 0 && bones[j + 1] >= 0) {
                    float pos[2][3];
                    BOUNDS_COPY(pos[0], &ob->mtx[bones[j]][12]);
                    BOUNDS_COPY(pos[1], &ob->mtx[bones[j + 1]][12]);
                    findBestBonePos((BbOb *)ob, i, pos[0], pos[1], start[j], end[j]);
                }
            }
        }
        if (g) {
            float radiusSq[2], minT[2], maxT[2];
            float low[2][3], high[2][3];
            int counts[3], best;
            counts[0] = counts[1] = counts[2] = 0;
            radiusSq[0] = radiusSq[1] = 0.0f;
            minT[0] = minT[1] = boundsMinT[0];
            maxT[0] = maxT[1] = boundsMaxT[0];
            for (; g->end >= 0; g++) {
                verts = sub->verts + g->start * 3;
                flags = sub->flags + g->start * 4;
                for (j = 0; j < g->count; j++, verts += 3, flags += 4) {
                    float v[3], delta[3], closest[3], dist;
                    BOUNDS_COPY(v, verts);
                    if (part->type == 0) {
                        matrixVecMul(ob->mtx[part->mtxidx], v);
                    } else {
                        switch (*flags) {
                        case 0: matrixVecMul(ob->mtx[parent->mtxidx], v); break;
                        case 1: matrixVecMul(ob->mtx[child->mtxidx], v); break;
                        case 2: matrixVecMul(ob->mtx[part->mtxidx], v); break;
                        }
                    }
                    for (k = 0; k < 3; k++) {
                        if (v[k] < min[k]) min[k] = v[k];
                        if (v[k] > max[k]) max[k] = v[k];
                    }
                    if (part->type == 0) counts[2]++;
                    else counts[*flags]++;
                    if (shape->kind == 1) {
                        float x = origin[0] - v[0];
                        float y = origin[1] - v[1];
                        float z = origin[2] - v[2];
                        dist = x * x + y * y + z * z;
                        if (dist > radiusSq[0]) radiusSq[0] = dist;
                    } else {
                        for (k = 0; k < 2; k++) {
                            if (bones[k] >= 0 && bones[k + 1] >= 0) {
                                float t;
                                delta[0] = end[k][0] - start[k][0];
                                delta[1] = end[k][1] - start[k][1];
                                delta[2] = end[k][2] - start[k][2];
                                dist = hitTestDistancePointToLineSquared(v, start[k], delta, closest);
                                t = 0.0f;
                                for (n = 0; n < 3; n++) {
                                    if (delta[n] != 0.0f) {
                                        float p = (closest[n] - start[k][n]) / delta[n];
                                        if (BOUNDS_ABS(p) > BOUNDS_ABS(t)) t = p;
                                    }
                                }
                                if (t < minT[k]) {
                                    minT[k] = t;
                                    BOUNDS_COPY(low[k], closest);
                                }
                                if (t > maxT[k]) {
                                    maxT[k] = t;
                                    BOUNDS_COPY(high[k], closest);
                                }
                                if (dist > radiusSq[k]) radiusSq[k] = dist;
                            }
                        }
                    }
                }
            }
            best = 0;
            for (j = 1; j < 3; j++) {
                if (counts[j] > counts[best]) best = j;
            }
            switch (best) {
            case 0: shape->bone = parent->mtxidx; break;
            case 1: shape->bone = child->mtxidx; break;
            case 2: shape->bone = part->mtxidx; break;
            }
            if (shape->kind == 1) {
                float inv[16];
                shape->radiusSq = radiusSq[0];
                BOUNDS_COPY(shape->a, origin);
                sceVu0InversMatrix(inv, ob->mtx[shape->bone]);
                matrixVecMul(inv, shape->a);
            } else {
                float inv[16];
                int best = -1;
                for (j = 0; j < 2; j++) {
                    if (bones[j] >= 0 && bones[j + 1] >= 0) {
                        if (best < 0 || radiusSq[j] < radiusSq[best]) best = j;
                    }
                }
                shape->radiusSq = radiusSq[best];
                BOUNDS_COPY(shape->a, low[best]);
                BOUNDS_COPY(shape->b, high[best]);
                sceVu0InversMatrix(inv, ob->mtx[shape->bone]);
                matrixVecMul(inv, shape->a);
                matrixVecMul(inv, shape->b);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        float half = (max[i] - min[i]) * 0.5f;
        center[i] = min[i] + half;
        if (half > radius) radius = half;
    }
    radius += 0.1f;
    for (i = 0; i < 3; i++) {
        chr->min[i] = center[i] - radius;
        chr->max[i] = center[i] + radius;
    }
}
__asm__(".purgem sw\n.purgem lw\n.purgem boundsSlots");
#undef BOUNDS_COPY
#undef BOUNDS_CHILD
#undef BOUNDS_ABS

void matrixTransRotY(float *, float, float, float, float);
void matrixVecMulAligned(float *, float *);
void matrixRotY(float *, float);
float hitTestDistancePointToLineSegmentSquared(float *, float *, float *, float *);
float hitTestDistanceLineSegmentToPlane(float *, float *, float *, float *, float *, float *);
float hitTestDistanceLineSegmentToLineSegmentSquared(float *, float *, float *, float *, float *, float *);
#define HIT_SUB(r, a, b)          \
    {                             \
        (r)[0] = (a)[0] - (b)[0]; \
        (r)[1] = (a)[1] - (b)[1]; \
        (r)[2] = (a)[2] - (b)[2]; \
    }
#define HIT_COPY(r, a)   \
    {                    \
        (r)[0] = (a)[0]; \
        (r)[1] = (a)[1]; \
        (r)[2] = (a)[2]; \
    }
#define HIT_DOT(a, b) ((a)[0] * (b)[0] + (a)[1] * (b)[1] + (a)[2] * (b)[2])
#define SWIPE_CROSS(r, a, b)                        \
    {                                               \
        (r)[0] = (a)[1] * (b)[2] - (a)[2] * (b)[1]; \
        (r)[1] = (a)[2] * (b)[0] - (a)[0] * (b)[2]; \
        (r)[2] = (a)[0] * (b)[1] - (a)[1] * (b)[0]; \
    }
#define SWIPE_WEDGE(q, c, d)        \
    {                               \
        HIT_SUB(u, first, origin);  \
        HIT_SUB(v, q, origin);      \
        HIT_SUB(w, second, origin); \
        SWIPE_CROSS(c, u, w);       \
        SWIPE_CROSS(d, u, v);       \
        if (HIT_DOT(c, d) < 0)      \
            continue;               \
        SWIPE_CROSS(d, v, w);       \
        if (HIT_DOT(c, d) < 0)      \
            continue;               \
    }


int hittestLineBox(float *, float *, float *, float *);
int hitTestLineCylinder(float *, float *, float *, float *, float, float *, float *);
int hitTestLineSphere(float *, float *, float *, float, float *, float *);
int hittestLineTri(float *, float *, float *, float *, float *, float *, float *);
#define LINE_VERTEX(dst, src)                                 \
    {                                                         \
        HIT_COPY(dst, src);                                   \
        if (!part->type)                                      \
            matrixVecMul(ob->mtx[part->mtxidx], dst);       \
        else                                                  \
            switch (*fl) {                                    \
            case 0:                                           \
                matrixVecMul(ob->mtx[parent->mtxidx], dst); \
                break;                                        \
            case 1:                                           \
                matrixVecMul(ob->mtx[child->mtxidx], dst);  \
                break;                                        \
            case 2:                                           \
                matrixVecMul(ob->mtx[part->mtxidx], dst);   \
                break;                                        \
            }                                                 \
        fl += 4;                                              \
    }
#define LINE_HIT(h, n, d)         \
    {                             \
        float distance;           \
        HIT_SUB(d, h, origin);    \
        distance = HIT_DOT(d, d); \
        if (distance < best) {    \
            best = distance;      \
            found = i;            \
            HIT_COPY(point, h);   \
            HIT_COPY(dir, n);     \
        }                         \
    }
/**
 * Tests a ray against a character and reports the hit nearest to the ray start.
 * @behavior Rejects by the character's bounding cube, then tests each part's sphere or capsule in
 *     character-local space. With flags bit 1 the parts that pass are tested triangle by triangle.
 *     On a hit writes pos, normal and s_PossibleLastHitPart.
 * @param prop Character prop.
 * @param start Ray start in world space.
 * @param direction Ray direction. The sphere test expects a unit vector.
 * @param end Far end of the segment, used only for the early reject when mode is 0.
 * @param mode 0 rejects when the whole segment lies outside the cube on one side. Nonzero skips
 *     that reject.
 * @param[out] pos Hit position in world space. May be null.
 * @param[out] normal Hit normal. May be null.
 * @param flags Bit 0 tests only an upright cylinder of height 1.8 and squared radius 0.09. Bit 1
 *     requires a triangle hit.
 * @return 1 on a hit, otherwise 0. With flags bit 0, the hitTestLineCylinder result.
 * @note The flags bit 0 path does not update s_PossibleLastHitPart. The cube center offset is
 *     added to the position without applying the character's yaw.
 */
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos,
                   float *normal, int flags) {
    ChrInstance *ob = (ChrInstance *)prop->ob;
    int *count = &ob->model->numparts;
    ModelPart *parts = (ModelPart *)count - *count;
    int found = 0, i;
    float point[3] = {0, 0, 0}, dir[3] = {0, 1, 0};
    float best = lineLimit[0];
    float m[16], inv[16], origin[4], ray[4], min[4], max[4], hit[4];
    CnChr *chr = (CnChr *)prop->door;

    if (flags & 1) {

        hit[0] = prop->pos[0];
        hit[1] = prop->pos[1] + 1.8f;
        hit[2] = prop->pos[2];
        return hitTestLineCylinder(start, direction, prop->pos, hit, 0.09f, pos, normal);
    }
    min[0] = prop->pos[0] + chr->min[0];
    min[1] = prop->pos[1] + chr->min[1];
    min[2] = prop->pos[2] + chr->min[2];
    max[0] = prop->pos[0] + chr->max[0];
    max[1] = prop->pos[1] + chr->max[1];
    max[2] = prop->pos[2] + chr->max[2];
    if (!mode) {
        if ((start[0] < min[0] && end[0] < min[0]) || (start[0] > max[0] && end[0] > max[0]) ||
            (start[1] < min[1] && end[1] < min[1]) || (start[1] > max[1] && end[1] > max[1]) ||
            (start[2] < min[2] && end[2] < min[2]) || (start[2] > max[2] && end[2] > max[2]))
            return 0;
    }
    if (hittestLineBox(start, direction, min, max)) {
        HIT_SUB(origin, start, prop->pos);
        HIT_COPY(ray, direction);
        matrixRotY(m, prop->yaw * 3.14159265f / 180);
        sceVu0InversMatrix(inv, m);
        matrixVecMulAligned(inv, origin);
        matrixVecMulAligned(inv, ray);
        for (i = 0; i < *count; i++) {
            ModelPart *part = parts + i;
            ModelPart *parent = part->parent >= 0 ? parts + part->parent : 0;
            ModelPart *child = part->child >= 0 ? parts + part->child : 0;
            ModelVerts *sub = &part->sub;
            BbGeom *geom = part->geom;
            ChrHitShape *shape = chr->parts + i;
            float norm[4], center[4], a[4], b[4];
            int ok;
            if (!geom)
                continue;
            if (shape->kind == 1) {
                HIT_COPY(center, shape->a);
                matrixVecMulAligned(ob->mtx[shape->bone], center);
                ok = hitTestLineSphere(origin, ray, center, shape->radiusSq, hit, norm);
            } else {
                HIT_COPY(a, shape->a);
                HIT_COPY(b, shape->b);
                matrixVecMulAligned(ob->mtx[shape->bone], a);
                matrixVecMulAligned(ob->mtx[shape->bone], b);
                ok = hitTestLineCylinder(origin, ray, a, b, shape->radiusSq, hit, norm);
            }
            if (!ok)
                continue;
            if (flags & 2) {
                for (; geom->end >= 0; geom++) {
                    int *strip = sub->strips + geom->stripIndex * 4;
                    float(*verts)[3] = (float(*)[3])sub->verts + geom->start;
                    unsigned char *fl = sub->flags + geom->start * 4;
                    int done = 0;
                    int size = *strip & 32767, last = *strip & 32768;
                    register int reverse asm("$19") = ((*strip >> 16) ^ 1) & 1;
                    while (!done) {
                        float tri[3][3];
                        int k = 2, j;
                        LINE_VERTEX(tri[0], verts[0]);
                        LINE_VERTEX(tri[1], verts[1]);
                        for (j = 0; j < size - 2; j++) {
                            float *x, *y, *z;
                            float h[4], n[4], d[4];
                            LINE_VERTEX(tri[k], verts[2]);
                            x = tri[k == 2 ? 0 : k + 1];
                            if (reverse) {
                                y = tri[k == 0 ? 2 : k - 1];
                                z = tri[k];
                            } else {
                                y = tri[k];
                                z = tri[k == 0 ? 2 : k - 1];
                            }
                            if (hittestLineTri(origin, ray, x, y, z, h, n))
                                LINE_HIT(h, n, d);
                            if (++k == 3)
                                k = 0;
                            verts++;
                            reverse = 1 - reverse;
                        }
                        verts += 2;
                        if (!last) {
                            strip += 4;
                            size = *strip & 32767;
                            last = *strip & 32768;
                            reverse = ((*strip >> 16) ^ 1) & 1;
                        } else
                            done = 1;
                    }
                }
            } else {
                float delta[4];
                LINE_HIT(hit, norm, delta);
            }
        }
        if (best < lineLimit[0]) {
            if (pos) {
                HIT_COPY(pos, point);
                matrixVecMul(m, pos);
                pos[0] += prop->pos[0];
                pos[1] += prop->pos[1];
                pos[2] += prop->pos[2];
            }
            if (normal) {
                float scale = 1.0f / sqrtf(HIT_DOT(dir, dir));
                normal[0] = dir[0] * scale;
                normal[1] = dir[1] * scale;
                normal[2] = dir[2] * scale;
                matrixVecMul(m, normal);
            }
            s_PossibleLastHitPart = found;
            return 1;
        }
    }
    return 0;
}

#undef LINE_VERTEX
#undef LINE_HIT

/**
 * Tests the triangular area swept between two edges from one origin against a character's hit
 * shapes.
 * @behavior Works in character-local space. Keeps the part closest to the swipe plane whose
 *     contact point lies between the edges, writes it to s_PossibleLastHitPart, and on a hit
 *     writes pos and normal in world space.
 * @param prop Character prop.
 * @param start Shared origin of the two edges, world space.
 * @param a Far end of the first edge, world space.
 * @param b Far end of the second edge, world space.
 * @param[out] pos Hit position. May be null.
 * @param[out] normal Unit vector from the part toward the hit. May be null.
 * @return 1 on a hit, otherwise 0.
 * @bug For spheres the projection onto the plane uses the unsigned plane distance, so a center
 *     behind the plane is moved away from it.
 * @bug For spheres the edge test squares an already squared distance before comparing it with
 *     radiusSq.
 * @hazard Parallel edges give a zero plane normal and divide by zero.
 */
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal) {
    ChrInstance *ob = (ChrInstance *)prop->ob;
    int *count = &ob->model->numparts;
    CnChr *chr = (CnChr *)prop->door;
    float point[3] = {0, 0, 0}, dir[3] = {0, 1, 0};
    float m[16], origin[4], first[4], second[4], u[4], v[4], w[4], n[4];
    float center[4], delta[4], q[4], near[4], p0[4], d[4];
    float best = swipeLimit[0];
    ChrHitShape *part;
    float length;
    float inv;
    int i;

    length = (a[0] - start[0]) * (a[0] - start[0]) + (a[1] - start[1]) * (a[1] - start[1]) +
             (a[2] - start[2]) * (a[2] - start[2]);
    HIT_SUB(origin, start, prop->pos);
    HIT_SUB(first, a, prop->pos);
    HIT_SUB(second, b, prop->pos);
    matrixTransRotY(m, 0, 0, 0, -(prop->yaw * 3.14159265f / 180));
    matrixVecMulAligned(m, origin);
    matrixVecMulAligned(m, first);
    matrixVecMulAligned(m, second);
    HIT_SUB(u, first, origin);
    HIT_SUB(v, second, origin);
    SWIPE_CROSS(n, u, v);
    inv = 1.0f / sqrtf(HIT_DOT(n, n));
    n[0] *= inv;
    n[1] *= inv;
    n[2] *= inv;
    for (i = 0; i < *count; i++) {
        part = &chr->parts[i];
        if (part->kind == 1) {

            float dist;
            register float t asm("$f21");
            register float value asm("$f22");
            HIT_COPY(center, part->a);
            matrixVecMulAligned(ob->mtx[part->bone], center);
            HIT_SUB(delta, center, origin);
            dist = HIT_DOT(delta, delta);
            if (dist > length + part->radiusSq)
                continue;
            dist = HIT_DOT(delta, n);
            dist = dist >= 0 ? dist : -dist;
            value = t = dist * dist;
            if (t > part->radiusSq)
                continue;
            {
                float f = hitTestDistancePointToLineSegmentSquared(center, second, origin, near);
                if (f * f <= part->radiusSq ||
                    ((f = hitTestDistancePointToLineSegmentSquared(center, first, origin, near)),
                     f * f <= part->radiusSq)) {
                    HIT_COPY(q, near);
                } else {
                    q[0] = center[0] - dist * n[0];
                    q[1] = center[1] - dist * n[1];
                    q[2] = center[2] - dist * n[2];
                }
            }
            SWIPE_WEDGE(q, p0, d);
            if (value < best) {
                best = t;
                HIT_COPY(point, q);
                HIT_SUB(dir, q, center);
                s_PossibleLastHitPart = i;
            }
        } else {
            float center[4], q[4], near[4], c[4], d[4];
            float dist;
            register float value asm("$f21");
            HIT_COPY(p0, part->a);
            HIT_COPY(delta, part->b);
            matrixVecMulAligned(ob->mtx[part->bone], p0);
            matrixVecMulAligned(ob->mtx[part->bone], delta);
            if (hitTestDistancePointToLineSegmentSquared(origin, p0, delta, center) > length + part->radiusSq)
                continue;
            dist = hitTestDistanceLineSegmentToPlane(p0, delta, origin, n, 0, q);
            value = dist = dist * dist;
            if (dist > part->radiusSq)
                continue;
            if (hitTestDistanceLineSegmentToLineSegmentSquared(p0, delta, second, origin, 0, near) <=
                    part->radiusSq ||
                hitTestDistanceLineSegmentToLineSegmentSquared(p0, delta, first, origin, 0, near) <=
                    part->radiusSq) {
                HIT_COPY(q, near);
            }
            SWIPE_WEDGE(q, c, d);
            if (value < best) {
                best = dist;
                HIT_COPY(point, q);
                HIT_SUB(dir, q, center);
                s_PossibleLastHitPart = i;
            }
        }
    }
    if (best < swipeLimit[0]) {
        if (pos) {
            HIT_COPY(pos, point);
            matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180);
            matrixVecMul(m, pos);
        }
        if (normal) {
            float inv;
            inv = 1.0f / sqrtf(HIT_DOT(dir, dir));
            normal[0] = dir[0] * inv;
            normal[1] = dir[1] * inv;
            normal[2] = dir[2] * inv;
            matrixRotY(m, prop->yaw * 3.14159265f / 180);
            matrixVecMul(m, normal);
        }
        return 1;
    }
    return 0;
}
#undef HIT_SUB
#undef HIT_COPY
#undef HIT_DOT
#undef SWIPE_CROSS
#undef SWIPE_WEDGE






CnProp *propNew(int model, float x, float y, float z, float angle);

/**
 * Spawns a character: creates its prop, fills its table slot and picks mode, team, colour and
 * name.
 * @behavior Writes chrnew_lastchrnum, creates a prop with propNew at the pad or the given
 *     position, links prop and chrinfo slot, calls chrRespawn, sets the scale and optionally
 *     builds the hit shapes.
 * @param type Character type, index into chrs. Not range checked.
 * @param head Head number. With the game settings it selects mode 1, 2 or 3.
 * @param alt Nonzero uses the second model of the type.
 * @param chrnum Slot in the character table. Not range checked.
 * @param pad Spawn pad index, or negative to use x, y, z and angle.
 * @param bbox Nonzero calls initialiseChrBoundingBoxData.
 * @param x Position x, used when pad is negative.
 * @param y Position y, used when pad is negative.
 * @param z Position z, used when pad is negative.
 * @param angle Facing angle, used when pad is negative.
 * @return The new prop.
 */
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle) {
    CnProp *prop;
    CnChr *c;
    int model;
    chrnew_lastchrnum = type;
    if (alt) {
        model = chrs[type].model2;
    } else {
        model = chrs[type].model;
    }
    if (pad < 0) {
        prop = propNew(model, x, y, z, angle);
    } else {
        prop = propNew(model, levelpads[pad].pos[0], levelpads[pad].pos[1], levelpads[pad].pos[2], levelpads[pad].angle);
    }
    c = &((CnChr *)chrinfo)[chrnum];
    prop->flags10 = 289;
    ((ChrInstance *)prop->ob)->mask |= 0xc000;
    c->chrnum = chrnum;
    c->mode = 0;
    prop->yawMin = prop->yaw;
    prop->door = (DoorData *)c;
    c->prop = prop;
    c->type = type;
    c->head = head;
    if (curgameparms[18] == 7 || (curgameparms[20] & 0x100) || (curgameparms[18] == 6 && lvlevelnum == 8)) {
        if ((head >= 40 && head < 45) || head == 60 || head == 61 || head == 64) {
            if (c->chrnum >= lvnumplayers) {
                c->mode = 1;
            }
        }
    }
    if (head >= 79) {
        c->mode = 3;
    }
    if (curgameparms[18] == 7 || (curgameparms[20] & 0x400)) {
        if (head >= 69 && head < 73) {
            c->mode = 2;
        }
    }
    if (curgameparms[20] & 1) {
        switch (curgameparms[18]) {
        case 6:
            c->team = 5;
            break;
        case 7:
            if (c->chrnum < lvnumplayers) {
                c->team = 1;
                break;
            }
            c->team = 5;
            break;
        default:
            c->team = 5;
            break;
        }
        c->colour = (teamdata - 1)[c->team].colour;
    } else {
        c->team = chrnum + 1;
        c->colour = charcolours[chrnum % 14];
    }
#ifdef VERSION_US_1_1
    c->name = (char *)chrs[type].text;
#else
    c->name = languages[cur_language][chrs[type].name];
#endif
    memset(c->kills, 0, sizeof(c->kills));
    c->score = 0;
    c->hands[1].prop = 0;
    c->hands[0].prop = 0;
    c->bagprop = 0;
    chrRespawn((int *)c);
    c->scale = chrs[type].scale;
    if (bbox) {
        initialiseChrBoundingBoxData((ChrBounds *)c);
    }
    return prop;
}


unsigned int newrnd(void);
int chrGetChrHeadProp(int, int);
int closestpad(float *, float);
/**
 * Returns a character record to its freshly spawned state.
 * @behavior Resets prop alpha and flag bits, per-life fields, timers, floor heights and mine
 *     slots, finds the nearest pad, zeroes the root positions of both animation slots of the
 *     prop's object instance, sets movement values by the character mode (0 and 1
 *     randomised with newrnd) and picks the head prop.
 * @param c Character record as an int array, with mode, type, head and prop set.
 * @note Mode 2 also sets the right hand item to 26. Mode 3 sets both hand items to 0. Mine slots
 *     are cleared without resetting the mines' owner.
 */
void chrRespawn(int *c) {
    CnChr *chr = (CnChr *)c;
    Prop *p = chr->prop;
    int i, mode;
    ChrInstance *instance;

    p->scale = 1.0f;
    p->flags10 = (p->flags10 | 0x40000031) & 0xcfffffff;
    chr->toughness = 0;
    chr->killer = 0;
    chr->animFlags = 1;
    chr->hiddenFlags = 0;
    if (levelpads) chr->curpad = closestpad(p->pos, chr->toughness);
    else chr->curpad = 1;
    chr->slowness = 0.5f;
    chr->highlightTimer = 2.5f;
    chr->targetAngle = 0;
    chr->stuckTimer = 1.0f;
    chr->miss = 0.5f;
    chr->weight = 1.0f;
    chr->moveAngle = 0;
    chr->speed = 0;
    chr->stateSeconds = 0;
    chr->tauntTimer = 0;
    chr->hitTimer = 0;
    chr->shotClock = 0;
    chr->raiseTimer = 0;
    chr->floorBeforeMove = respawnMax[0];
    chr->aimPitch = 0;
    chr->behavior = 32;
    chr->stateFlags = 288;
    chr->facing = p->yawMin;
    chr->padStepsLeft = 0;
    chr->padRetries = 0;
    chr->prevBehavior = 0;
    chr->queuedBehavior = 0;
    chr->stateId = 0;
    chr->restoreOnRespawn = 0;
    chr->targetVisible = 0;
    chr->watchedPlayer = -1;
    chr->shotType = 0;
    chr->target = 0;
    chr->wantedPickup = 0;
    chr->stuckCount = 0;
    chr->burstShots = 0;
    chr->pathIndex = 0;
    chr->walkTarget[0] = p->pos[0];
    chr->walkTarget[1] = p->pos[1];
    chr->walkTarget[2] = p->pos[2];
    chr->origin[0] = p->pos[0];
    chr->origin[1] = p->pos[1];
    chr->origin[2] = p->pos[2];
    chr->blocked = 1;
    chr->attacker = -1;
    chr->bulletType = 0;
    chr->stamp = 0;
    chr->floor = 0;
    chr->remote = 0;
    chr->hitMarker = 0;
    chr->spawnPending = 0;
    chr->informRadiusSq = 36.0f;
    chr->padb48 = 6.0f;
    chr->floorHeight = respawnMax[0];
    chr->shotPos[0] = 0;
    chr->shotPos[1] = 0;
    chr->shotPos[2] = 0;
    chr->clearedAfterShot[0] = 0;
    chr->clearedAfterShot[1] = 0;
    chr->clearedAfterShot[2] = 0;
    chr->fallSpeed = 0;
    chr->idleTimer = 0;

    instance = (ChrInstance *)p->ob;
    mode = chr->mode;
    for (i = 19; i >= 0; --i) chr->mines[i] = 0;
    chr->spread = 0.02f;
    instance->a.pos[0] = 0;
    instance->a.pos[1] = 0;
    instance->a.pos[2] = 0;
    instance->a.prev[0] = 0;
    instance->a.prev[1] = 0;
    instance->a.prev[2] = 0;
    instance->b.pos[0] = 0;
    instance->b.pos[1] = 0;
    instance->b.pos[2] = 0;
    instance->b.prev[0] = 0;
    instance->b.prev[1] = 0;
    instance->b.prev[2] = 0;
    if (curgameparms[18] == 6) chr->padfc = 0;

    switch (mode) {
    case 0:
        chr->speedLimit = chr->runSpeed = 8.0f - newrnd() * 2.3283064e-10f * 2.0f;
        chr->walkSpeed = 4.0f - newrnd() * 2.3283064e-10f;
        chr->acceleration = 0.25f;
        chr->turnRate = 8.0f;
        chr->viewConeLimit = 0.5f;
        break;
    case 3:
        chr->hands[1].type = 0;
        chr->hands[0].type = 0;
        chr->speedLimit = chr->runSpeed = 8.0f;
        chr->walkSpeed = 4.0f;
        chr->acceleration = 0.25f;
        chr->turnRate = 10.0f;
        chr->viewConeLimit = 0;
        break;
    case 1:
        chr->speedLimit = chr->runSpeed = newrnd() * 2.3283064e-10f + 2.0f;
        chr->walkSpeed = newrnd() * 2.3283064e-10f * 0.75f + 1.0f;
        chr->acceleration = 0.25f;
        chr->turnRate = 3.5f;
        chr->viewConeLimit = 0;
        break;
    case 2:
        chr->hands[1].type = 26;
        chr->speedLimit = chr->runSpeed = 8.0f;
        chr->walkSpeed = 3.0f;
        chr->acceleration = 0.25f;
        chr->turnRate = 6.5f;
        chr->viewConeLimit = 0.25f;
        break;
    }
    chr->headProp = chrGetChrHeadProp(chr->type, chr->head);
}


/**
 * Maps a body type to the number of its removable head prop.
 * @behavior Table lookup with no side effects.
 * @param body Body type.
 * @param head Ignored. It is overwritten before use.
 * @return 431 to 496 for bodies 0-24, 26-38, 40-58, 60-64 and 69-72, otherwise -1.
 */
int chrGetChrHeadPropUse(int body, int head) {
    head = -1;
    switch (body) {
    case 0:
        head = 431;
        break;
    case 1:
        head = 432;
        break;
    case 2:
        head = 433;
        break;
    case 3:
        head = 434;
        break;
    case 4:
        head = 435;
        break;
    case 5:
        head = 436;
        break;
    case 6:
        head = 437;
        break;
    case 7:
        head = 438;
        break;
    case 8:
        head = 439;
        break;
    case 9:
        head = 440;
        break;
    case 10:
        head = 441;
        break;
    case 11:
        head = 442;
        break;
    case 12:
        head = 443;
        break;
    case 13:
        head = 444;
        break;
    case 14:
        head = 445;
        break;
    case 15:
        head = 446;
        break;
    case 16:
        head = 447;
        break;
    case 17:
        head = 448;
        break;
    case 18:
        head = 449;
        break;
    case 19:
        head = 450;
        break;
    case 20:
        head = 451;
        break;
    case 21:
        head = 452;
        break;
    case 22:
        head = 453;
        break;
    case 23:
        head = 454;
        break;
    case 24:
        head = 455;
        break;
    case 26:
        head = 456;
        break;
    case 27:
        head = 457;
        break;
    case 28:
        head = 458;
        break;
    case 29:
        head = 459;
        break;
    case 30:
        head = 460;
        break;
    case 31:
        head = 461;
        break;
    case 32:
        head = 462;
        break;
    case 33:
        head = 463;
        break;
    case 34:
        head = 464;
        break;
    case 35:
        head = 465;
        break;
    case 36:
        head = 466;
        break;
    case 37:
        head = 467;
        break;
    case 38:
        head = 468;
        break;
    case 40:
        head = 469;
        break;
    case 41:
        head = 470;
        break;
    case 42:
        head = 471;
        break;
    case 43:
        head = 472;
        break;
    case 44:
        head = 473;
        break;
    case 45:
        head = 474;
        break;
    case 46:
        head = 475;
        break;
    case 47:
        head = 476;
        break;
    case 48:
        head = 477;
        break;
    case 49:
        head = 478;
        break;
    case 50:
        head = 479;
        break;
    case 51:
        head = 480;
        break;
    case 52:
        head = 481;
        break;
    case 53:
        head = 482;
        break;
    case 54:
        head = 483;
        break;
    case 55:
        head = 484;
        break;
    case 56:
        head = 485;
        break;
    case 57:
        head = 486;
        break;
    case 58:
        head = 487;
        break;
    case 60:
        head = 488;
        break;
    case 61:
        head = 489;
        break;
    case 62:
        head = 490;
        break;
    case 63:
        head = 491;
        break;
    case 64:
        head = 492;
        break;
    case 69:
        head = 493;
        break;
    case 70:
        head = 494;
        break;
    case 71:
        head = 495;
        break;
    case 72:
        head = 496;
        break;
    }
    return head;
}
int chrGetChrHeadPropUse(int body, int head);

/**
 * Decides whether a character gets a separate head prop and which one.
 * @behavior With cheat bit 0x4000 allowed, selected and unlocked, maps every body. Otherwise maps
 *     the body only for heads 40-49, 60, 61 and 64. No side effects.
 * @param body Body type that chooses the prop.
 * @param head Head number that gates the lookup when the cheat is off.
 * @return The head prop number, or -1 for none.
 */
int chrGetChrHeadProp(int body, int head) {
    int prop;

    if ((allowedcheats & selectedcheats & unlockedcheats & 0x4000) != 0) {
        prop = chrGetChrHeadPropUse(body, head);
    } else {
        switch (head) {
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 60:
        case 61:
        case 64:
            prop = chrGetChrHeadPropUse(body, head);
            break;
        default:
            prop = -1;
            break;
        }
    }
    return prop;
}



/**
 * Assigns the team and colour of a character according to the level and game mode.
 * @behavior Level 25 and modes 6 and 7 force team 5. Modes 1 to 5 use the configured team when
 *     teams are on, else team idx + 1 with a player colour. Other modes change nothing. Writes
 *     chr->team and chr->colour.
 * @param chr Character record. Its chrnum selects the configured team.
 */
void chrSelectTeam(ChrSelect *chr) {
    int idx = chr->chrnum;
    int team;
    if (lvlevelnum == 25) {
    t5:
        chr->team = 5;
        chr->colour = teamdata[4].colour;
        return;
    }
    switch (curgameparms[18]) {
    case 6:
        goto t5;
    case 7:
        chr->team = 5;
        chr->colour = teamdata[4].colour;
        break;
    case 1: case 2: case 3: case 4: case 5:
        if (curgameparms[20] & 1) {
            team = ((unsigned char *)curgameparms)[35 + idx];
            chr->team = team;
            chr->colour = (teamdata - 1)[team].colour;
        } else {
            chr->team = idx + 1;
            chr->colour = charcolours[idx % 14];
        }
        break;
    }
}
void propAddPreLoad(int prop);
void soundAddPreLoad(int snd);

/**
 * Queues the assets a character type needs before the level starts.
 * @behavior Calls propAddPreLoad for the model and any head prop, and soundAddPreLoad for up to 18
 *     and 6 entries of the two zero terminated sound lists.
 * @param chr Character type, index into chrs. Not range checked.
 * @param head Head number passed to chrGetChrHeadProp.
 * @hazard Each sound loop reads the entry before checking the bound, so a full list is read one
 *     entry past its end.
 */
void chrPreload(int chr, int head) {
    ChrSounds *s = (ChrSounds *)chrs[chr].sounds;
    int i;
    int p;
    propAddPreLoad(chrs[chr].model);
    for (i = 0; s->hurt[i] != 0 && i < 18; i++) {
        soundAddPreLoad(s->hurt[i]);
    }
    for (i = 0; s->death[i] != 0 && i < 6; i++) {
        soundAddPreLoad(s->death[i]);
    }
    p = chrGetChrHeadProp(chr, head);
    if (p != -1) {
        propAddPreLoad(p);
    }
}

/**
 * Empties the ammunition reserve of a character.
 * @behavior Zeroes the 60 bytes at offset 620 of the record.
 * @param chr Character record.
 */
void chrResetAmmo(u8 *chr) {
    memset(((CnChr *)chr)->slotAmmo, 0, sizeof(((CnChr *)chr)->slotAmmo));
}

/**
 * Strips a character of everything it carries, dropping the visible items into the world.
 * @behavior Skips modes 2 and 3. Otherwise drops the flag (updating team flag state) and both hand
 *     props, zeroes the combo, hand types, clips and two flag bits, and disowns and forgets the 20
 *     mines.
 * @param[in,out] chr Character record.
 */
void chrClearGuns(ChrGunClear *chr) {
    int i;
    Bullet **mines;
    if (chr->mode == 2 || chr->mode == 3) {
        return;
    }
    if (chr->bagprop != 0) {
        updateTeamFlags(chr->prop, chr->bagprop, 0);
        propDrop(chr->bagprop, chr, 0);
        chr->bagprop = 0;
    }
    if (chr->hands[1].prop != 0) {
        propDrop(chr->hands[1].prop, chr, &chr->hands[1].type);
        chr->hands[1].prop = 0;
    }
    if (chr->hands[0].prop != 0) {
        propDrop(chr->hands[0].prop, chr, &chr->hands[0].type);
        chr->hands[0].prop = 0;
    }
    chr->combo = 0;
    chr->pendingCombo = 0;
    chr->hands[1].type = -1;
    chr->hands[0].type = -1;
    mines = chr->mines;
    for (i = 32; i >= 0; i--) {
        chr->combos[i] = 0;
    }
    chr->stateFlags &= ~6U;
    for (i = 0; i < 20; i++) {
        if (mines[i] != 0) {
            mines[i]->player = -1;
        }
        mines[i] = 0;
    }
}


unsigned int newrnd(void);
int curAnim(SdProp *p, int anim);
void setAnim(SdProp *p, int anim, float a, float b);
int checkInFront(SdProp *p, float *v, float f);

/**
 * Picks and starts the death animation from the weapon, hit part, surroundings and facing.
 * @behavior Calls setAnim on the prop, using newrnd for variants. Mode 1 characters play 577 or
 *     579 unless already doing so. Others play 471 for weapon -1, a set for pad flag 2, weapons
 *     8-18 from the front, parts 3-6, or a fall backward or forward. Skeleton mode 1 offsets the
 *     animation by 21.
 * @param prop Character prop.
 * @param weapon Weapon that killed, or -1.
 * @param pos Hit position.
 * @param dir Hit direction. A point 100 units back along it is used for the facing test.
 * @param hit Model part that was hit.
 * @param front 1 when hit from the front.
 */
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front) {
    CnChr *chr = (CnChr *)prop->door;
    int anim;
    unsigned int r;
    float v[3];
    if (chr->mode != 1) {
        if (weapon == -1) {
            setAnim(prop, 471, 0.0f, 1.0f);
            return;
        }
        if (levelpads[chr->curpad].flags & 2) {
            anim = 570;
            r = newrnd() % 3;
            if (r != 0) {
                anim = r == 1 ? 571 : 578;
            }
        } else if (weapon >= 8 && weapon < 19 && front == 1) {
            anim = 572;
            r = newrnd() & 3;
            if (r != 0) {
                if (r == front) {
                    anim = 573;
                } else {
                    anim = r == 2 ? 574 : 575;
                }
            }
        } else if (hit == 5 || hit == 3 || hit == 6 || hit == 4) {
            switch (hit) {
            case 3:
                anim = 582;
                break;
            case 5:
                anim = 583;
                break;
            case 4:
                anim = 584;
                break;
            case 6:
                anim = 585;
                break;
            }
        } else if (weapon > 0) {
            v[0] = pos[0] - dir[0] * 100.0f;
            v[1] = pos[1] - dir[1] * 100.0f;
            v[2] = pos[2] - dir[2] * 100.0f;
            if (checkInFront(prop, v, 0.0f)) {
                anim = newrnd() % 9 + 568;
                if (anim >= 572) {
                    anim += 4;
                }
                if (anim == 580) {
                    anim++;
                }
                if (prop->handlerFlags != 0 && (anim == 568 || anim == 579)) {
                    anim = newrnd() % 3 + 576;
                }
            } else {
                r = newrnd() & 1;
                anim = !r ? 566 : 567;
            }
            if (prop->handlerFlags == 0 && chr->animFlags == 1 && chr->speed > chr->walkSpeed) {
                if (newrnd() % 5 == 0) {
                    anim = 580;
                }
            }
        } else {
            anim = newrnd() % 9 + 568;
            if (anim >= 572) {
                anim += 4;
            }
            if (anim == 580) {
                anim++;
            }
        }
    } else {
        if (curAnim(prop, 577) || curAnim(prop, 579)) {
            return;
        }
        if (newrnd() * 2.3283064e-10f > 0.5f) {
            setAnim(prop, 577, 0.0f, 1.0f);
        } else {
            setAnim(prop, 579, 0.0f, 1.0f);
        }
        return;
    }
    if (((ChrInstance *)prop->ob)->skel->idx == 1) {
        anim += 21;
    }
    if (anim == 599) {
        setAnim(prop, 599, 0.0f, 2.0f);
    } else {
        setAnim(prop, anim, 0.0f, 1.0f);
    }
}
/**
 * Keeps the per-team flag state bits in step with a flag being taken or let go.
 * @behavior Sets or clears bits in teamflag[0..4]: bit 0 or 1 for the carrier's team (enemy or own
 *     flag), bit 2 or 3 for the other entries.
 * @param prop Prop of the carrying character.
 * @param bagprop Flag prop. Its flag record gives the home team.
 * @param pickedUp 1 sets the bits, 0 clears them. Other values do nothing.
 * @hazard A carrier team outside 0 to 4 matches no entry, so every entry gets the bit for other
 *     teams.
 */
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp) {
    int team = ((CnChr *)prop->door)->team;
    int homeTeam = ((NewPickupData *)bagprop->door)->team;
    int i;

    if (pickedUp == 0) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~1;
                } else {
                    teamflag[i] &= ~4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~2;
                } else {
                    teamflag[i] &= ~8;
                }
            }
        }
    } else if (pickedUp == 1) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 1;
                } else {
                    teamflag[i] |= 4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 2;
                } else {
                    teamflag[i] |= 8;
                }
            }
        }
    }
}
/**
 * Scores a character's kills against other teams, optionally net of its own deaths.
 * @behavior Sums the character's kill table over characters of other teams. With game flag 0x10
 *     subtracts every death of the character. No side effects.
 * @param c Character record viewed as a loss table row. Its first word is its index.
 * @return The kill score. It can be negative with flag 0x10.
 */
int chrCountKills(ChrLossEntry *c) {
    int sum = 0;
    int i;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (((ChrLossEntry *)chrinfo)[i].team != c->team) {
            sum += c->kills[i];
        }
    }
    if (curgameparms[20] & 0x10) {
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            sum -= ((ChrLossEntry *)chrinfo)[i].kills[c->chrnum];
        }
    }
    return sum;
}
/**
 * Counts how many times a character has been killed, by anyone including itself.
 * @behavior Sums entry *c of every active character's kill table. No side effects.
 * @param c Pointer to the character index, the first word of its record.
 * @return The number of deaths.
 */
int chrCountLosses(int *c) {
    int total = lvnumplayers + numactivechars;
    int sum = 0;
    int i;
    for (i = 0; i < total; i++) {
        sum += ((ChrLossEntry *)chrinfo)[i].kills[*c];
    }
    return sum;
}

/**
 * Totals the score of a team under the current game mode's scoring rule.
 * @behavior Over all active characters on the team, adds chrCountKills in mode 3 or the stored
 *     score in modes 1, 2 and 4 to 7. No side effects.
 * @param team Team number.
 * @return The total, or 0 in other modes.
 */
int teamGetScore(int team) {
    int score = 0;
    int i;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        CnChr *entries = (CnChr *)chrinfo;

        if (entries[i].team == team) {
            switch (curgameparms[18]) {
            case 3:
                score += chrCountKills(&((ChrLossEntry *)entries)[i]);
                break;
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
                score += entries[i].score;
                break;
            }
        }
    }
    return score;
}
/**
 * Reports one character's score under the current game mode's scoring rule.
 * @behavior Returns chrCountKills in mode 3 or the stored score in modes 1, 2 and 4 to 7. No side
 *     effects.
 * @param index Character table index. Not range checked.
 * @return The score, or 0 in other modes.
 */
int chrGetScore(int index) {
    int score;

    switch (curgameparms[18]) {
    case 3:
        score = chrCountKills(&((ChrLossEntry *)chrinfo)[index]);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7: {
        const CnChr *entry = chrinfo;
        return (entry + index)->score;
    }
    default:
        score = 0;
        break;
    }
    return score;
}

/**
 * Looks up how large the model of a character type is drawn.
 * @behavior Reads the chrs table. No side effects.
 * @param type Character type. Not range checked.
 * @return The scale factor.
 */
float chrGetScale(int type) {
    return chrs[type].scale;
}

