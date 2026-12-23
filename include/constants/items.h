#ifndef GUARD_CONSTANTS_ITEMS_H
#define GUARD_CONSTANTS_ITEMS_H

#define ITEM_NONE 0

// Balls
#define ITEM_MASTER_BALL 1
#define ITEM_ULTRA_BALL 2
#define ITEM_GREAT_BALL 3
#define ITEM_POKE_BALL 4
#define ITEM_SAFARI_BALL 5
#define ITEM_NET_BALL 6
#define ITEM_DIVE_BALL 7
#define ITEM_NEST_BALL 8
#define ITEM_REPEAT_BALL 9
#define ITEM_TIMER_BALL 10
#define ITEM_LUXURY_BALL 11
#define ITEM_PREMIER_BALL 12

// Note: If moving ball IDs around, updating FIRST_BALL/LAST_BALL is not sufficient
//       Several places expect the ball IDs to be first and contiguous (e.g. gBattlescriptsForBallThrow and MON_DATA_POKEBALL)
//       If adding new balls, it's easiest to insert them after the last ball and increment the below IDs (and removing ITEM_034 for example)
#define FIRST_BALL ITEM_MASTER_BALL
#define LAST_BALL  ITEM_PREMIER_BALL

// Pokémon Items
#define ITEM_POTION 13
#define ITEM_ANTIDOTE 14
#define ITEM_BURN_HEAL 15
#define ITEM_ICE_HEAL 16
#define ITEM_AWAKENING 17
#define ITEM_PARALYZE_HEAL 18
#define ITEM_FULL_RESTORE 19
#define ITEM_MAX_POTION 20
#define ITEM_HYPER_POTION 21
#define ITEM_SUPER_POTION 22
#define ITEM_FULL_HEAL 23
#define ITEM_REVIVE 24
#define ITEM_MAX_REVIVE 25
#define ITEM_FRESH_WATER 26
#define ITEM_SODA_POP 27
#define ITEM_LEMONADE 28
#define ITEM_MOOMOO_MILK 29
#define ITEM_ENERGY_POWDER 30
#define ITEM_ENERGY_ROOT 31
#define ITEM_HEAL_POWDER 32
#define ITEM_REVIVAL_HERB 33
#define ITEM_ETHER 34
#define ITEM_MAX_ETHER 35
#define ITEM_ELIXIR 36
#define ITEM_MAX_ELIXIR 37
#define ITEM_LAVA_COOKIE 38
#define ITEM_BLUE_FLUTE 39
#define ITEM_YELLOW_FLUTE 40
#define ITEM_RED_FLUTE 41
#define ITEM_BLACK_FLUTE 42
#define ITEM_WHITE_FLUTE 43
#define ITEM_BERRY_JUICE 44
#define ITEM_SACRED_ASH 45
#define ITEM_SHOAL_SALT 46
#define ITEM_SHOAL_SHELL 47
#define ITEM_RED_SHARD 48
#define ITEM_BLUE_SHARD 49
#define ITEM_YELLOW_SHARD 50
#define ITEM_GREEN_SHARD 51
#define ITEM_034 52
#define ITEM_BATTLE_FLAG ITEM_034 // Moemon Co-op
#define ITEM_035 53
#define ITEM_036 54
#define ITEM_037 55
#define ITEM_038 56
#define ITEM_039 57
#define ITEM_03A 58
#define ITEM_03B 59
#define ITEM_03C 60
#define ITEM_03D 61
#define ITEM_03E 62
#define ITEM_HP_UP 63
#define ITEM_PROTEIN 64
#define ITEM_IRON 65
#define ITEM_CARBOS 66
#define ITEM_CALCIUM 67
#define ITEM_RARE_CANDY 68
#define ITEM_PP_UP 69
#define ITEM_ZINC 70
#define ITEM_PP_MAX 71
#define ITEM_048 72

// Moemon Co-op: special POKé BALLS (MoeGatcha only; mp_ballstyle.c). A Moemon caught in
// one keeps POKé BALL as its ball and the special one in its ball style.
#define ITEM_LOVE_BALL ITEM_035
#define ITEM_FRIEND_BALL ITEM_036
#define ITEM_FAST_BALL ITEM_037
#define ITEM_LEVEL_BALL ITEM_038
#define ITEM_LURE_BALL ITEM_039
#define ITEM_HEAVY_BALL ITEM_03A
#define ITEM_MOON_BALL ITEM_03B
#define ITEM_DREAM_BALL ITEM_03C
#define ITEM_HEAL_BALL ITEM_03D
#define ITEM_DUSK_BALL ITEM_03E
#define ITEM_QUICK_BALL ITEM_048
// The GENESIS / EPOCH BALLS: Pokémon Red's and Crystal's own POKé BALLS (mp_legacy_balls.c)
#define ITEM_GENESIS_BALL ITEM_052
#define ITEM_EPOCH_BALL ITEM_057
// The ASTRAL BALL: never misses, never breaks, and what it catches is shiny (mp_ballstyle.c MP_Astral_*)
#define ITEM_ASTRAL_BALL ITEM_058
#define ITEM_GUARD_SPEC 73
#define ITEM_DIRE_HIT 74
#define ITEM_X_ATTACK 75
#define ITEM_X_DEFEND 76
#define ITEM_X_SPEED 77
#define ITEM_X_ACCURACY 78
#define ITEM_X_SPECIAL 79
#define ITEM_POKE_DOLL 80
#define ITEM_FLUFFY_TAIL 81
#define ITEM_052 82
#define ITEM_SUPER_REPEL 83
#define ITEM_MAX_REPEL 84
#define ITEM_ESCAPE_ROPE 85
#define ITEM_REPEL 86
#define ITEM_057 87
#define ITEM_058 88
#define ITEM_059 89
#define ITEM_05A 90
#define ITEM_05B 91
#define ITEM_05C 92
#define ITEM_SUN_STONE 93
#define ITEM_MOON_STONE 94
#define ITEM_FIRE_STONE 95
#define ITEM_THUNDER_STONE 96
#define ITEM_WATER_STONE 97
#define ITEM_LEAF_STONE 98
#define ITEM_063 99
#define ITEM_064 100
#define ITEM_065 101
#define ITEM_066 102

// Unusable
#define ITEM_TINY_MUSHROOM 103
#define ITEM_BIG_MUSHROOM 104
#define ITEM_069 105
#define ITEM_PEARL 106
#define ITEM_BIG_PEARL 107
#define ITEM_STARDUST 108
#define ITEM_STAR_PIECE 109
#define ITEM_NUGGET 110
#define ITEM_HEART_SCALE 111
#define ITEM_070 112
#define ITEM_071 113
#define ITEM_072 114
#define ITEM_073 115
#define ITEM_074 116
#define ITEM_075 117
#define ITEM_076 118
#define ITEM_077 119
#define ITEM_078 120

// Mails
#define ITEM_ORANGE_MAIL 121
#define ITEM_HARBOR_MAIL 122
#define ITEM_GLITTER_MAIL 123
#define ITEM_MECH_MAIL 124
#define ITEM_WOOD_MAIL 125
#define ITEM_WAVE_MAIL 126
#define ITEM_BEAD_MAIL 127
#define ITEM_SHADOW_MAIL 128
#define ITEM_TROPIC_MAIL 129
#define ITEM_DREAM_MAIL 130
#define ITEM_FAB_MAIL 131
#define ITEM_RETRO_MAIL 132

#define FIRST_MAIL_INDEX ITEM_ORANGE_MAIL

// Berries
#define ITEM_CHERI_BERRY 133
#define ITEM_CHESTO_BERRY 134
#define ITEM_PECHA_BERRY 135
#define ITEM_RAWST_BERRY 136
#define ITEM_ASPEAR_BERRY 137
#define ITEM_LEPPA_BERRY 138
#define ITEM_ORAN_BERRY 139
#define ITEM_PERSIM_BERRY 140
#define ITEM_LUM_BERRY 141
#define ITEM_SITRUS_BERRY 142
#define ITEM_FIGY_BERRY 143
#define ITEM_WIKI_BERRY 144
#define ITEM_MAGO_BERRY 145
#define ITEM_AGUAV_BERRY 146
#define ITEM_IAPAPA_BERRY 147
#define ITEM_RAZZ_BERRY 148
#define ITEM_BLUK_BERRY 149
#define ITEM_NANAB_BERRY 150
#define ITEM_WEPEAR_BERRY 151
#define ITEM_PINAP_BERRY 152
#define ITEM_POMEG_BERRY 153
#define ITEM_KELPSY_BERRY 154
#define ITEM_QUALOT_BERRY 155
#define ITEM_HONDEW_BERRY 156
#define ITEM_GREPA_BERRY 157
#define ITEM_TAMATO_BERRY 158
#define ITEM_CORNN_BERRY 159
#define ITEM_MAGOST_BERRY 160
#define ITEM_RABUTA_BERRY 161
#define ITEM_NOMEL_BERRY 162
#define ITEM_SPELON_BERRY 163
#define ITEM_PAMTRE_BERRY 164
#define ITEM_WATMEL_BERRY 165
#define ITEM_DURIN_BERRY 166
#define ITEM_BELUE_BERRY 167
#define ITEM_LIECHI_BERRY 168
#define ITEM_GANLON_BERRY 169
#define ITEM_SALAC_BERRY 170
#define ITEM_PETAYA_BERRY 171
#define ITEM_APICOT_BERRY 172
#define ITEM_LANSAT_BERRY 173
#define ITEM_STARF_BERRY 174
#define ITEM_ENIGMA_BERRY 175

#define FIRST_BERRY_INDEX ITEM_CHERI_BERRY
#define LAST_BERRY_INDEX  ITEM_ENIGMA_BERRY

#define ITEM_UNUSED_BERRY_1 176
#define ITEM_UNUSED_BERRY_2 177
#define ITEM_UNUSED_BERRY_3 178

#define MAX_BERRY_INDEX ITEM_UNUSED_BERRY_3

// Battle Held items
#define ITEM_BRIGHT_POWDER 179
#define ITEM_WHITE_HERB 180
#define ITEM_MACHO_BRACE 181
#define ITEM_EXP_SHARE 182
#define ITEM_QUICK_CLAW 183
#define ITEM_SOOTHE_BELL 184
#define ITEM_MENTAL_HERB 185
#define ITEM_CHOICE_BAND 186
#define ITEM_KINGS_ROCK 187
#define ITEM_SILVER_POWDER 188
#define ITEM_AMULET_COIN 189
#define ITEM_CLEANSE_TAG 190
#define ITEM_SOUL_DEW 191
#define ITEM_DEEP_SEA_TOOTH 192
#define ITEM_DEEP_SEA_SCALE 193
#define ITEM_SMOKE_BALL 194
#define ITEM_EVERSTONE 195
#define ITEM_FOCUS_BAND 196
#define ITEM_LUCKY_EGG 197
#define ITEM_SCOPE_LENS 198
#define ITEM_METAL_COAT 199
#define ITEM_LEFTOVERS 200
#define ITEM_DRAGON_SCALE 201
#define ITEM_LIGHT_BALL 202
#define ITEM_SOFT_SAND 203
#define ITEM_HARD_STONE 204
#define ITEM_MIRACLE_SEED 205
#define ITEM_BLACK_GLASSES 206
#define ITEM_BLACK_BELT 207
#define ITEM_MAGNET 208
#define ITEM_MYSTIC_WATER 209
#define ITEM_SHARP_BEAK 210
#define ITEM_POISON_BARB 211
#define ITEM_NEVER_MELT_ICE 212
#define ITEM_SPELL_TAG 213
#define ITEM_TWISTED_SPOON 214
#define ITEM_CHARCOAL 215
#define ITEM_DRAGON_FANG 216
#define ITEM_SILK_SCARF 217
#define ITEM_UP_GRADE 218
#define ITEM_SHELL_BELL 219
#define ITEM_SEA_INCENSE 220
#define ITEM_LAX_INCENSE 221
#define ITEM_LUCKY_PUNCH 222
#define ITEM_METAL_POWDER 223
#define ITEM_THICK_CLUB 224
#define ITEM_STICK 225
#define ITEM_0E2 226
#define ITEM_0E3 227
#define ITEM_0E4 228
#define ITEM_0E5 229
#define ITEM_0E6 230
#define ITEM_0E7 231
#define ITEM_0E8 232
#define ITEM_0E9 233
#define ITEM_0EA 234
#define ITEM_0EB 235
#define ITEM_0EC 236
#define ITEM_0ED 237
#define ITEM_0EE 238
#define ITEM_0EF 239
#define ITEM_0F0 240
#define ITEM_0F1 241
#define ITEM_0F2 242
#define ITEM_0F3 243
#define ITEM_0F4 244
#define ITEM_0F5 245
#define ITEM_0F6 246
#define ITEM_0F7 247
#define ITEM_0F8 248
#define ITEM_0F9 249
#define ITEM_0FA 250
#define ITEM_0FB 251
#define ITEM_0FC 252
#define ITEM_0FD 253

// Contest held items
#define ITEM_RED_SCARF 254
#define ITEM_BLUE_SCARF 255
#define ITEM_PINK_SCARF 256
#define ITEM_GREEN_SCARF 257
#define ITEM_YELLOW_SCARF 258

// Key Items
#define ITEM_MACH_BIKE 259
#define ITEM_COIN_CASE 260
#define ITEM_ITEMFINDER 261
#define ITEM_OLD_ROD 262
#define ITEM_GOOD_ROD 263
#define ITEM_SUPER_ROD 264
#define ITEM_SS_TICKET 265
#define ITEM_CONTEST_PASS 266
#define ITEM_10B 267
#define ITEM_WAILMER_PAIL 268
#define ITEM_DEVON_GOODS 269
#define ITEM_SOOT_SACK 270
#define ITEM_BASEMENT_KEY 271
#define ITEM_ACRO_BIKE 272
#define ITEM_POKEBLOCK_CASE 273
#define ITEM_LETTER 274
#define ITEM_EON_TICKET 275
#define ITEM_RED_ORB 276
#define ITEM_BLUE_ORB 277
#define ITEM_SCANNER 278
#define ITEM_GO_GOGGLES 279
#define ITEM_METEORITE 280
#define ITEM_ROOM_1_KEY 281
#define ITEM_ROOM_2_KEY 282
#define ITEM_ROOM_4_KEY 283
#define ITEM_ROOM_6_KEY 284
#define ITEM_STORAGE_KEY 285
#define ITEM_ROOT_FOSSIL 286
#define ITEM_CLAW_FOSSIL 287
#define ITEM_DEVON_SCOPE 288

// TMs/HMs
#define ITEM_TM01 289
#define ITEM_TM02 290
#define ITEM_TM03 291
#define ITEM_TM04 292
#define ITEM_TM05 293
#define ITEM_TM06 294
#define ITEM_TM07 295
#define ITEM_TM08 296
#define ITEM_TM09 297
#define ITEM_TM10 298
#define ITEM_TM11 299
#define ITEM_TM12 300
#define ITEM_TM13 301
#define ITEM_TM14 302
#define ITEM_TM15 303
#define ITEM_TM16 304
#define ITEM_TM17 305
#define ITEM_TM18 306
#define ITEM_TM19 307
#define ITEM_TM20 308
#define ITEM_TM21 309
#define ITEM_TM22 310
#define ITEM_TM23 311
#define ITEM_TM24 312
#define ITEM_TM25 313
#define ITEM_TM26 314
#define ITEM_TM27 315
#define ITEM_TM28 316
#define ITEM_TM29 317
#define ITEM_TM30 318
#define ITEM_TM31 319
#define ITEM_TM32 320
#define ITEM_TM33 321
#define ITEM_TM34 322
#define ITEM_TM35 323
#define ITEM_TM36 324
#define ITEM_TM37 325
#define ITEM_TM38 326
#define ITEM_TM39 327
#define ITEM_TM40 328
#define ITEM_TM41 329
#define ITEM_TM42 330
#define ITEM_TM43 331
#define ITEM_TM44 332
#define ITEM_TM45 333
#define ITEM_TM46 334
#define ITEM_TM47 335
#define ITEM_TM48 336
#define ITEM_TM49 337
#define ITEM_TM50 338
#define ITEM_HM01 339
#define ITEM_HM02 340
#define ITEM_HM03 341
#define ITEM_HM04 342
#define ITEM_HM05 343
#define ITEM_HM06 344
#define ITEM_HM07 345
#define ITEM_HM08 346

// Unknown
#define ITEM_15B 347
#define ITEM_15C 348

// FireRed/LeafGreen
#define ITEM_OAKS_PARCEL 349
#define ITEM_SINNOH_PARCEL ITEM_OAKS_PARCEL   // Moemon Kai: SINNOH's PARCEL from BARRY's mother (KANTO's OAK'S PARCEL is ITEM_PARCEL)
#define ITEM_POKE_FLUTE 350
#define ITEM_SECRET_KEY 351
#define ITEM_BIKE_VOUCHER 352
#define ITEM_GOLD_TEETH 353
#define ITEM_OLD_AMBER 354
#define ITEM_CARD_KEY 355
#define ITEM_LIFT_KEY 356
#define ITEM_HELIX_FOSSIL 357
#define ITEM_DOME_FOSSIL 358
#define ITEM_SILPH_SCOPE 359
#define ITEM_BICYCLE 360
#define ITEM_TOWN_MAP 361
#define ITEM_VS_SEEKER 362
#define ITEM_FAME_CHECKER 363
#define ITEM_TM_CASE 364
#define ITEM_BERRY_POUCH 365
#define ITEM_TEACHY_TV 366
#define ITEM_TRI_PASS 367
#define ITEM_RAINBOW_PASS 368
#define ITEM_TEA 369
#define ITEM_MYSTIC_TICKET 370
#define ITEM_AURORA_TICKET 371
#define ITEM_POWDER_JAR 372
#define ITEM_RUBY 373
#define ITEM_SAPPHIRE 374

// Emerald
#define ITEM_MAGMA_EMBLEM 375
#define ITEM_OLD_SEA_MAP 376

// Moemon Kai: the e-Reader Berries (Japanese Ruby/Sapphire cards), each its own item
// (berry numbers BERRY_PUMKIN.. follow ITEM_UNUSED_BERRY_3's; see ITEM_TO_BERRY)
#define ITEM_PUMKIN_BERRY 377
#define ITEM_DRASH_BERRY 378
#define ITEM_EGGANT_BERRY 379
#define ITEM_STRIB_BERRY 380
#define ITEM_CHILAN_BERRY 381
#define ITEM_NUTPEA_BERRY 382
#define ITEM_GINEMA_BERRY 383
#define ITEM_KUO_BERRY 384
#define ITEM_YAGO_BERRY 385
#define ITEM_TOUGA_BERRY 386
#define ITEM_NINIKU_BERRY 387
#define ITEM_TOPO_BERRY 388

#define FIRST_EREADER_BERRY ITEM_PUMKIN_BERRY
#define LAST_EREADER_BERRY  ITEM_TOPO_BERRY
#define NUM_EREADER_BERRIES (LAST_EREADER_BERRY - FIRST_EREADER_BERRY + 1)

// Moemon Kai: newer games' items
#define ITEM_QUICK_POWDER 389       // DITTO's Speed x2 (not while transformed)
#define ITEM_EVIOLITE 390           // DEFENSE / SP. DEF x1.5 for a Moemon that can still evolve
// Local specialties like the LAVA COOKIE: heal all status problems and confusion
#define ITEM_OLD_GATEAU 391
#define ITEM_CASTELIACONE 392
#define ITEM_LUMIOSE_GALETTE 393
#define ITEM_SHALOUR_SABLE 394
#define ITEM_BIG_MALASADA 395
#define ITEM_PEWTER_CRUNCHIES 396
#define ITEM_RAGE_CANDY_BAR 397
#define FIRST_TREAT_ITEM ITEM_OLD_GATEAU
#define LAST_TREAT_ITEM  ITEM_RAGE_CANDY_BAR
#define IS_TREAT_ITEM(item) ((item) >= FIRST_TREAT_ITEM && (item) <= LAST_TREAT_ITEM)

// Moemon Kai: the CANDY JAR (key item: candies from released Moemon, CONVERT to RARE CANDY; mp_candy.c)
#define ITEM_CANDY_JAR 398

// Moemon Kai: the CARD CASE (key item: the optional card game; src/tcg)
#define ITEM_CARD_CASE 399

// Moemon Kai: Gen 4 items (tools/moemon_gen4/gen_items.py)
#define ITEM_X_SP_DEF 400
#define ITEM_HONEY 401
#define ITEM_ARMOR_FOSSIL 402
#define ITEM_SKULL_FOSSIL 403
#define ITEM_RARE_BONE 404
#define ITEM_SHINY_STONE 405
#define ITEM_DUSK_STONE 406
#define ITEM_DAWN_STONE 407
#define ITEM_OVAL_STONE 408
#define ITEM_ODD_KEYSTONE 409
#define ITEM_GRISEOUS_ORB 410
#define ITEM_ADAMANT_ORB 411
#define ITEM_LUSTROUS_ORB 412
#define ITEM_WIDE_LENS 413
#define ITEM_MUSCLE_BAND 414
#define ITEM_WISE_GLASSES 415
#define ITEM_EXPERT_BELT 416
#define ITEM_LIGHT_CLAY 417
#define ITEM_LIFE_ORB 418
#define ITEM_POWER_HERB 419
#define ITEM_TOXIC_ORB 420
#define ITEM_FLAME_ORB 421
#define ITEM_FOCUS_SASH 422
#define ITEM_ZOOM_LENS 423
#define ITEM_METRONOME 424
#define ITEM_IRON_BALL 425
#define ITEM_LAGGING_TAIL 426
#define ITEM_DESTINY_KNOT 427
#define ITEM_BLACK_SLUDGE 428
#define ITEM_ICY_ROCK 429
#define ITEM_SMOOTH_ROCK 430
#define ITEM_HEAT_ROCK 431
#define ITEM_DAMP_ROCK 432
#define ITEM_GRIP_CLAW 433
#define ITEM_CHOICE_SCARF 434
#define ITEM_STICKY_BARB 435
#define ITEM_POWER_BRACER 436
#define ITEM_POWER_BELT 437
#define ITEM_POWER_LENS 438
#define ITEM_POWER_BAND 439
#define ITEM_POWER_ANKLET 440
#define ITEM_POWER_WEIGHT 441
#define ITEM_SHED_SHELL 442
#define ITEM_BIG_ROOT 443
#define ITEM_CHOICE_SPECS 444
#define ITEM_FLAME_PLATE 445
#define ITEM_SPLASH_PLATE 446
#define ITEM_ZAP_PLATE 447
#define ITEM_MEADOW_PLATE 448
#define ITEM_ICICLE_PLATE 449
#define ITEM_FIST_PLATE 450
#define ITEM_TOXIC_PLATE 451
#define ITEM_EARTH_PLATE 452
#define ITEM_SKY_PLATE 453
#define ITEM_MIND_PLATE 454
#define ITEM_INSECT_PLATE 455
#define ITEM_STONE_PLATE 456
#define ITEM_SPOOKY_PLATE 457
#define ITEM_DRACO_PLATE 458
#define ITEM_DREAD_PLATE 459
#define ITEM_IRON_PLATE 460
#define ITEM_ODD_INCENSE 461
#define ITEM_ROCK_INCENSE 462
#define ITEM_FULL_INCENSE 463
#define ITEM_WAVE_INCENSE 464
#define ITEM_ROSE_INCENSE 465
#define ITEM_LUCK_INCENSE 466
#define ITEM_PURE_INCENSE 467
#define ITEM_PROTECTOR 468
#define ITEM_ELECTIRIZER 469
#define ITEM_MAGMARIZER 470
#define ITEM_DUBIOUS_DISC 471
#define ITEM_REAPER_CLOTH 472
#define ITEM_RAZOR_CLAW 473
#define ITEM_RAZOR_FANG 474
#define FIRST_GEN4_ITEM ITEM_X_SP_DEF
#define LAST_GEN4_ITEM  ITEM_RAZOR_FANG
#define FIRST_PLATE_ITEM ITEM_FLAME_PLATE
#define LAST_PLATE_ITEM  ITEM_IRON_PLATE

// end of Gen 4 items
// Moemon Kai: Gen 4 berries (tools/moemon_gen4/gen_berries.py)
#define ITEM_OCCA_BERRY 475
#define ITEM_PASSHO_BERRY 476
#define ITEM_WACAN_BERRY 477
#define ITEM_RINDO_BERRY 478
#define ITEM_YACHE_BERRY 479
#define ITEM_CHOPLE_BERRY 480
#define ITEM_KEBIA_BERRY 481
#define ITEM_SHUCA_BERRY 482
#define ITEM_COBA_BERRY 483
#define ITEM_PAYAPA_BERRY 484
#define ITEM_TANGA_BERRY 485
#define ITEM_CHARTI_BERRY 486
#define ITEM_KASIB_BERRY 487
#define ITEM_HABAN_BERRY 488
#define ITEM_COLBUR_BERRY 489
#define ITEM_BABIRI_BERRY 490
#define ITEM_MICLE_BERRY 491
#define ITEM_CUSTAP_BERRY 492
#define ITEM_JABOCA_BERRY 493
#define ITEM_ROWAP_BERRY 494
#define FIRST_GEN4_BERRY ITEM_OCCA_BERRY
#define LAST_GEN4_BERRY  ITEM_ROWAP_BERRY
#define NUM_GEN4_BERRIES (LAST_GEN4_BERRY - FIRST_GEN4_BERRY + 1)

// end of Gen 4 berries

// Moemon Kai: Johto / Kanto story items (tools/quetzal_port/gen_items.py)
#define ITEM_CLEAR_BELL 495
#define ITEM_TIDAL_BELL 496
#define ITEM_GS_BALL 497
#define ITEM_SILVER_WING 498
#define ITEM_RAINBOW_WING 499
#define ITEM_RED_SCALE 500
#define ITEM_SECRET_POTION 501
#define ITEM_MYSTERY_EGG 502
#define ITEM_PARCEL 503
#define ITEM_SQUIRTBOTTLE 504
#define ITEM_GRACIDEA 505
#define ITEM_SPORT_BALL 506
#define ITEM_UPGRADE 507
#define FIRST_QZ_ITEM ITEM_CLEAR_BELL
#define LAST_QZ_ITEM ITEM_UPGRADE

// end of Johto / Kanto items
// Moemon Kai: Gen 5-9 items (tools/moemon_gen59/gen_items.py)
#define ITEM_ICE_STONE 508
#define ITEM_SWEET_APPLE 509
#define ITEM_TART_APPLE 510
#define ITEM_SYRUPY_APPLE 511
#define ITEM_CRACKED_POT 512
#define ITEM_CHIPPED_POT 513
#define ITEM_UNREMARKABLE_TEACUP 514
#define ITEM_MASTERPIECE_TEACUP 515
#define ITEM_METAL_ALLOY 516
#define ITEM_SCROLL_OF_DARKNESS 517
#define ITEM_SCROLL_OF_WATERS 518
#define ITEM_AUSPICIOUS_ARMOR 519
#define ITEM_MALICIOUS_ARMOR 520
#define ITEM_WHIPPED_DREAM 521
#define ITEM_SACHET 522
#define ITEM_LINKING_CORD 523
#define ITEM_STRAWBERRY_SWEET 524
#define ITEM_LOVE_SWEET 525
#define ITEM_BERRY_SWEET 526
#define ITEM_CLOVER_SWEET 527
#define ITEM_FLOWER_SWEET 528
#define ITEM_STAR_SWEET 529
#define ITEM_RIBBON_SWEET 530
#define ITEM_FLOAT_STONE 531
#define ITEM_ABSORB_BULB 532
#define ITEM_CELL_BATTERY 533
#define ITEM_SNOWBALL 534
#define ITEM_ELECTRIC_SEED 535
#define ITEM_PSYCHIC_SEED 536
#define ITEM_MISTY_SEED 537
#define ITEM_GRASSY_SEED 538
#define ITEM_BOOSTER_ENERGY 539
#define ITEM_RED_NECTAR 540
#define ITEM_YELLOW_NECTAR 541
#define ITEM_PINK_NECTAR 542
#define ITEM_PURPLE_NECTAR 543
#define ITEM_ASSAULT_VEST 544
#define ITEM_ROCKY_HELMET 545
#define ITEM_AIR_BALLOON 546
#define ITEM_WEAKNESS_POLICY 547
#define ITEM_HEAVY_DUTY_BOOTS 548
#define ITEM_PIXIE_PLATE 549
#define ITEM_FAIRY_FEATHER 550
#define ITEM_GIMMIGHOUL_COIN 551
#define ITEM_LEADERS_CREST 552
#define ITEM_VENUSAURITE 553
#define ITEM_CHARIZARDITE_X 554
#define ITEM_CHARIZARDITE_Y 555
#define ITEM_BLASTOISINITE 556
#define ITEM_BEEDRILLITE 557
#define ITEM_PIDGEOTITE 558
#define ITEM_ALAKAZITE 559
#define ITEM_SLOWBRONITE 560
#define ITEM_GENGARITE 561
#define ITEM_KANGASKHANITE 562
#define ITEM_PINSIRITE 563
#define ITEM_GYARADOSITE 564
#define ITEM_AERODACTYLITE 565
#define ITEM_MEWTWONITE_X 566
#define ITEM_MEWTWONITE_Y 567
#define ITEM_AMPHAROSITE 568
#define ITEM_STEELIXITE 569
#define ITEM_SCIZORITE 570
#define ITEM_HERACRONITE 571
#define ITEM_HOUNDOOMINITE 572
#define ITEM_TYRANITARITE 573
#define ITEM_SCEPTILITE 574
#define ITEM_BLAZIKENITE 575
#define ITEM_SWAMPERTITE 576
#define ITEM_GARDEVOIRITE 577
#define ITEM_SABLENITE 578
#define ITEM_MAWILITE 579
#define ITEM_AGGRONITE 580
#define ITEM_MEDICHAMITE 581
#define ITEM_MANECTITE 582
#define ITEM_SHARPEDONITE 583
#define ITEM_CAMERUPTITE 584
#define ITEM_ALTARIANITE 585
#define ITEM_BANETTITE 586
#define ITEM_ABSOLITE 587
#define ITEM_GLALITITE 588
#define ITEM_SALAMENCITE 589
#define ITEM_METAGROSSITE 590
#define ITEM_LATIASITE 591
#define ITEM_LATIOSITE 592
#define ITEM_LOPUNNITE 593
#define ITEM_GARCHOMPITE 594
#define ITEM_LUCARIONITE 595
#define ITEM_ABOMASITE 596
#define ITEM_GALLADITE 597
#define ITEM_AUDINITE 598
#define ITEM_DIANCITE 599
#define ITEM_NORMALIUM_Z 600
#define ITEM_FIGHTINIUM_Z 601
#define ITEM_FLYINIUM_Z 602
#define ITEM_POISONIUM_Z 603
#define ITEM_GROUNDIUM_Z 604
#define ITEM_ROCKIUM_Z 605
#define ITEM_BUGINIUM_Z 606
#define ITEM_GHOSTIUM_Z 607
#define ITEM_STEELIUM_Z 608
#define ITEM_FIRIUM_Z 609
#define ITEM_WATERIUM_Z 610
#define ITEM_GRASSIUM_Z 611
#define ITEM_ELECTRIUM_Z 612
#define ITEM_PSYCHIUM_Z 613
#define ITEM_ICIUM_Z 614
#define ITEM_DRAGONIUM_Z 615
#define ITEM_DARKINIUM_Z 616
#define ITEM_FAIRIUM_Z 617
#define FIRST_GEN59_ITEM ITEM_ICE_STONE
#define LAST_GEN59_ITEM ITEM_FAIRIUM_Z

// Moemon Kai: TM51-TM92 (Diamond, Pearl and Platinum's), after TM01-TM50 and the HMs (tools/moemon_tms/gen_tm2.py)
#define ITEM_TM51 618
#define ITEM_TM52 619
#define ITEM_TM53 620
#define ITEM_TM54 621
#define ITEM_TM55 622
#define ITEM_TM56 623
#define ITEM_TM57 624
#define ITEM_TM58 625
#define ITEM_TM59 626
#define ITEM_TM60 627
#define ITEM_TM61 628
#define ITEM_TM62 629
#define ITEM_TM63 630
#define ITEM_TM64 631
#define ITEM_TM65 632
#define ITEM_TM66 633
#define ITEM_TM67 634
#define ITEM_TM68 635
#define ITEM_TM69 636
#define ITEM_TM70 637
#define ITEM_TM71 638
#define ITEM_TM72 639
#define ITEM_TM73 640
#define ITEM_TM74 641
#define ITEM_TM75 642
#define ITEM_TM76 643
#define ITEM_TM77 644
#define ITEM_TM78 645
#define ITEM_TM79 646
#define ITEM_TM80 647
#define ITEM_TM81 648
#define ITEM_TM82 649
#define ITEM_TM83 650
#define ITEM_TM84 651
#define ITEM_TM85 652
#define ITEM_TM86 653
#define ITEM_TM87 654
#define ITEM_TM88 655
#define ITEM_TM89 656
#define ITEM_TM90 657
#define ITEM_TM91 658
#define ITEM_TM92 659
#define ITEM_POKETCH 660   // Moemon Kai: SINNOH's watch of apps (src/sinnoh/poketch.c)
#define ITEM_POKE_RADAR 661   // Moemon Kai: shakes the grass (src/mp/mp_pokeradar.c)
#define ITEM_GALACTIC_KEY 662   // Moemon Kai: Platinum's (SINNOH's story: tools/sinnoh/gen_scripts.py)
#define ITEM_AZURE_FLUTE 663
#define ITEM_WORKS_KEY 664
#define ITEM_SUITE_KEY 665
#define ITEM_OAKS_LETTER 666
#define ITEM_MEMBER_CARD 667
#define ITEM_OLD_CHARM 668
#define ITEM_LUNAR_WING 669
#define ITEM_POFFIN_CASE 670
#define ITEM_VS_RECORDER 671
#define ITEM_EXPLORER_KIT 672
#define ITEM_COUPON_1 673
#define ITEM_COUPON_2 674
#define ITEM_COUPON_3 675
#define ITEM_SPRAYDUCK 676
#define ITEM_JOURNAL 677
#define ITEM_PAL_PAD 678
#define ITEM_SEAL_CASE 679
#define ITEM_FASHION_CASE 680
#define ITEM_GROWTH_MULCH 681
#define ITEM_DAMP_MULCH 682
#define ITEM_STABLE_MULCH 683
#define ITEM_GOOEY_MULCH 684
#define ITEM_MOENAV 685   // Moemon Kai: the MOéNAV as a key item outside HOENN once HOENN's LEAGUE is beaten
// Moemon Kai: JOHTO's APRICORNs (Crystal's fruit trees; KURT makes POKé BALLS of them: src/mp/mp_apricorn.c)
#define ITEM_RED_APRICORN 686
#define ITEM_BLU_APRICORN 687
#define ITEM_YLW_APRICORN 688
#define ITEM_GRN_APRICORN 689
#define ITEM_WHT_APRICORN 690
#define ITEM_BLK_APRICORN 691
#define ITEM_PNK_APRICORN 692
#define FIRST_APRICORN ITEM_RED_APRICORN
#define LAST_APRICORN ITEM_PNK_APRICORN
#define ITEM_POKEGEAR 693   // Moemon Kai: JOHTO's POKéGEAR (src/mp/mp_pokegear.c): on START there, a key item elsewhere

// Moemon Kai: the other regions' own HMs, for parity with their games (tools/moemon_tms/gen_tm2.py: FOREACH_HM2, TM/HM
// index 100 on, learnsets as gTm2Learnsets bits 42 on): SINNOH's ROCK CLIMB (Platinum's HM08) and DEFOG (HM05), JOHTO's
// WHIRLPOOL (Crystal's HM06)
#define ITEM_HM_ROCK_CLIMB 694
#define ITEM_HM_DEFOG 695
#define ITEM_HM_WHIRLPOOL 696
// Moemon Kai: TM93 on (Red / Blue and Crystal's TMs whose moves aren't on that number here): items 697 on
#include "constants/tms_hms_tm3.h"
#define ITEM_BLUE_CARD 744   // Moemon Kai: Crystal's BLUE CARD, BUENA's PASSWORD points (mp_buena.c; the points in VAR_JOHTO_BUENA_POINTS)
#define ITEM_BATTLE_TICKET 745   // Moemon Kai: the boat to BATTLE ISLAND (POKéMON STADIUM: mp_battleisland.c), after any ELITE FOUR
// Moemon Maker (M3b): the user's new items (MoemonMaker/database.txt `new item ID "NAME" base=ITEM_X`), at ids that never
// move; a slot no pack fills is "????????" and does nothing
#define ITEM_MAKER_FIRST (ITEM_BATTLE_TICKET + 1)
#define MAKER_ITEM_SLOTS 64
#define ITEM_MAKER_LAST (ITEM_MAKER_FIRST + MAKER_ITEM_SLOTS - 1)
#define IS_MAKER_ITEM(item) ((item) >= ITEM_MAKER_FIRST && (item) <= ITEM_MAKER_LAST)
#define MAKER_ITEM_RANGE [ITEM_MAKER_FIRST ... ITEM_MAKER_LAST]
#define ITEM_ORRE_TICKET (ITEM_MAKER_LAST + 1)   // Moemon Kai: the boat to ORRE (810: after the Maker's slots), after any ELITE FOUR
#define ITEM_MTN_BIKE (ITEM_ORRE_TICKET + 1)   // Moemon Kai: SINNOH's bike (Platinum's BICYCLE: the BICYCLE is KANTO's / JOHTO's)
// Moemon Kai: UNOVA's new items (tools/unova/gen_new_items.py)
#define ITEM_XTRANSCEIVER        812
#define ITEM_GRAM_1              813
#define ITEM_GRAM_2              814
#define ITEM_GRAM_3              815
#define ITEM_PROP_CASE           816
#define ITEM_LIBERTY_PASS        817
#define ITEM_PASS_ORB            818
#define ITEM_DRAGON_SKULL        819
#define ITEM_LIGHT_STONE         820
#define ITEM_DARK_STONE          821
#define ITEM_BIG_NUGGET          822
#define ITEM_PEARL_STRING        823
#define ITEM_COMET_SHARD         824
#define ITEM_BALM_MUSHROOM       825
#define ITEM_RELIC_COPPER        826
#define ITEM_RELIC_SILVER        827
#define ITEM_RELIC_GOLD          828
#define ITEM_RELIC_VASE          829
#define ITEM_RELIC_BAND          830
#define ITEM_RELIC_STATUE        831
#define ITEM_RELIC_CROWN         832
#define ITEM_COVER_FOSSIL        833
#define ITEM_PLUME_FOSSIL        834
#define ITEM_HEALTH_WING         835
#define ITEM_MUSCLE_WING         836
#define ITEM_RESIST_WING         837
#define ITEM_GENIUS_WING         838
#define ITEM_CLEVER_WING         839
#define ITEM_SWIFT_WING          840
#define ITEM_PRETTY_WING         841
#define ITEM_FIRE_GEM            842
#define ITEM_WATER_GEM           843
#define ITEM_ELECTRIC_GEM        844
#define ITEM_GRASS_GEM           845
#define ITEM_ICE_GEM             846
#define ITEM_FIGHTING_GEM        847
#define ITEM_POISON_GEM          848
#define ITEM_GROUND_GEM          849
#define ITEM_FLYING_GEM          850
#define ITEM_PSYCHIC_GEM         851
#define ITEM_BUG_GEM             852
#define ITEM_ROCK_GEM            853
#define ITEM_GHOST_GEM           854
#define ITEM_DRAGON_GEM          855
#define ITEM_DARK_GEM            856
#define ITEM_STEEL_GEM           857
#define ITEM_NORMAL_GEM          858
#define ITEM_PRISM_SCALE         859
#define ITEM_RED_CARD            860
#define ITEM_RING_TARGET         861
#define ITEM_BINDING_BAND        862
#define ITEM_EJECT_BUTTON        863
#define ITEM_SWEET_HEART         864
#define ITEM_POKE_TOY            865
#define FIRST_UNOVA_ITEM ITEM_XTRANSCEIVER
#define LAST_UNOVA_ITEM ITEM_POKE_TOY
#define IS_UNOVA_GEM(item) ((item) >= ITEM_FIRE_GEM && (item) <= ITEM_NORMAL_GEM)
#define IS_UNOVA_WING(item) ((item) >= ITEM_HEALTH_WING && (item) <= ITEM_SWIFT_WING)
// end of UNOVA's new items
// Moemon Kai: TM140 on (Black's TMs whose moves aren't TMs here: tools/moemon_tms/gen_tm4.py), items 866 on
#include "constants/tms_hms_tm4.h"
#include "constants/items_orre.h"   // Moemon Kai: ORRE's own items (tools/orre/gen_items.py), after the TMs
#define ITEMS_COUNT (LAST_ORRE_ITEM + 1)
// end of Gen 5-9 items
#define FIRST_PLATINUM_KEY_ITEM ITEM_GALACTIC_KEY
#define LAST_PLATINUM_ITEM ITEM_GOOEY_MULCH

// A special item id associated with "Cancel"/"Exit" etc. in a list of items or decorations
// Its icon is defined at ITEMS_COUNT as the "return to field" arrow
#define ITEM_LIST_END 0xFFFF

// Range of berries given out by various NPCS
#define FIRST_BERRY_MASTER_BERRY      ITEM_POMEG_BERRY
#define LAST_BERRY_MASTER_BERRY       ITEM_NOMEL_BERRY
#define FIRST_BERRY_MASTER_WIFE_BERRY ITEM_CHERI_BERRY
#define LAST_BERRY_MASTER_WIFE_BERRY  ITEM_SITRUS_BERRY
#define FIRST_KIRI_BERRY              ITEM_POMEG_BERRY
#define LAST_KIRI_BERRY               ITEM_NOMEL_BERRY
#define FIRST_ROUTE_114_MAN_BERRY     ITEM_RAZZ_BERRY
#define LAST_ROUTE_114_MAN_BERRY      ITEM_PINAP_BERRY

#define NUM_BERRY_MASTER_BERRIES          (LAST_BERRY_MASTER_BERRY - FIRST_BERRY_MASTER_BERRY + 1)
#define NUM_BERRY_MASTER_BERRIES_SKIPPED  (FIRST_BERRY_MASTER_BERRY - FIRST_BERRY_INDEX)
#define NUM_BERRY_MASTER_WIFE_BERRIES     (LAST_BERRY_MASTER_WIFE_BERRY - FIRST_BERRY_MASTER_WIFE_BERRY + 1)
#define NUM_KIRI_BERRIES                  (LAST_KIRI_BERRY - FIRST_KIRI_BERRY + 1)
#define NUM_KIRI_BERRIES_SKIPPED          (FIRST_KIRI_BERRY - FIRST_BERRY_INDEX)
#define NUM_ROUTE_114_MAN_BERRIES         (LAST_ROUTE_114_MAN_BERRY - FIRST_ROUTE_114_MAN_BERRY + 1)
#define NUM_ROUTE_114_MAN_BERRIES_SKIPPED (FIRST_ROUTE_114_MAN_BERRY - FIRST_BERRY_INDEX)

// Berry numbers: 1.. for CHERI..ENIGMA (and the three unused slots), then the e-Reader Berries
#define IS_EREADER_BERRY(itemId) ((itemId) >= FIRST_EREADER_BERRY && (itemId) <= LAST_EREADER_BERRY)
#define IS_GEN4_BERRY(itemId) ((itemId) >= FIRST_GEN4_BERRY && (itemId) <= LAST_GEN4_BERRY)   // Moemon Kai: OCCA..ROWAP
#define IS_BERRY_ITEM(itemId) (((itemId) >= FIRST_BERRY_INDEX && (itemId) <= LAST_BERRY_INDEX) || IS_EREADER_BERRY(itemId) || IS_GEN4_BERRY(itemId))
#define FIRST_EREADER_BERRY_TYPE (MAX_BERRY_INDEX - FIRST_BERRY_INDEX + 2)
#define FIRST_GEN4_BERRY_TYPE (FIRST_EREADER_BERRY_TYPE + NUM_EREADER_BERRIES)   // the Gen 4 berries follow the e-Reader ones
#ifdef MODERN   // C (only defined for C files; the scripts' assembler has no ?: and only names CHERI..ENIGMA)
#define ITEM_TO_BERRY(itemId) (IS_GEN4_BERRY(itemId) ? ((itemId) - FIRST_GEN4_BERRY + FIRST_GEN4_BERRY_TYPE) \
                             : IS_EREADER_BERRY(itemId) ? ((itemId) - FIRST_EREADER_BERRY + FIRST_EREADER_BERRY_TYPE) \
                                                          : (((itemId) - FIRST_BERRY_INDEX) + 1))
#else
#define ITEM_TO_BERRY(itemId) (((itemId) - FIRST_BERRY_INDEX) + 1)
#endif
#define BERRY_TO_ITEM(berry) ((berry) >= FIRST_GEN4_BERRY_TYPE ? ((berry) - FIRST_GEN4_BERRY_TYPE + FIRST_GEN4_BERRY) \
                            : (berry) >= FIRST_EREADER_BERRY_TYPE ? ((berry) - FIRST_EREADER_BERRY_TYPE + FIRST_EREADER_BERRY) \
                                                                  : ((berry) + FIRST_BERRY_INDEX - 1))
#define LAST_BERRY_TYPE ITEM_TO_BERRY(LAST_GEN4_BERRY)   // the highest berry number
// A berry's slot in tables made for the berry numbers (0-based)
#define BERRY_SLOT(itemId) (ITEM_TO_BERRY(itemId) - 1)
#define ITEM_TO_MAIL(itemId) ((itemId) - FIRST_MAIL_INDEX)
#define MAIL_NONE 0xFF

#define NUM_TECHNICAL_MACHINES 50
#define NUM_HIDDEN_MACHINES     8
#define NUM_TECHNICAL_MACHINES_2 42   // Moemon Kai: TM51-TM92
#define NUM_HIDDEN_MACHINES_2    3   // Moemon Kai: ROCK CLIMB, DEFOG, WHIRLPOOL (ITEM_HM_ROCK_CLIMB on)
#define NUM_TMHMS (NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES + NUM_TECHNICAL_MACHINES_2 + NUM_HIDDEN_MACHINES_2 + NUM_TECHNICAL_MACHINES_3 + NUM_TECHNICAL_MACHINES_4)
#define TMHM_INDEX_TM3 (NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES + NUM_TECHNICAL_MACHINES_2 + NUM_HIDDEN_MACHINES_2)   // (TM93 on: 103)
#define TMHM_INDEX_TM4 (TMHM_INDEX_TM3 + NUM_TECHNICAL_MACHINES_3)   // (TM140 on: 150)
// a TM / HM item <-> its index (TM01-TM50 0-49, HM01-HM08 50-57, TM51-TM92 58-99: the learnset bits and sTMHMMoves)
#define IS_ITEM_HM(item) (((item) >= ITEM_HM01 && (item) <= ITEM_HM08) || ((item) >= ITEM_HM_ROCK_CLIMB && (item) <= ITEM_HM_WHIRLPOOL))
#define IS_ITEM_TMHM(item) (((item) >= ITEM_TM01 && (item) <= ITEM_HM08) || ((item) >= ITEM_TM51 && (item) <= ITEM_TM92) \
                            || ((item) >= ITEM_HM_ROCK_CLIMB && (item) <= ITEM_HM_WHIRLPOOL) || ((item) >= ITEM_TM93 && (item) <= ITEM_TM139) \
                            || ((item) >= ITEM_TM140 && (item) <= LAST_TM4_ITEM))
#define TMHM_INDEX(item) ((item) >= ITEM_TM140 ? (item) - ITEM_TM140 + TMHM_INDEX_TM4 : (item) >= ITEM_TM93 ? (item) - ITEM_TM93 + TMHM_INDEX_TM3 : (item) >= ITEM_HM_ROCK_CLIMB ? (item) - ITEM_HM_ROCK_CLIMB + NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES + NUM_TECHNICAL_MACHINES_2 \
                         : (item) >= ITEM_TM51 ? (item) - ITEM_TM51 + NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES : (item) - ITEM_TM01)
#define TMHM_ITEM(index) ((index) >= TMHM_INDEX_TM4 ? (index) - TMHM_INDEX_TM4 + ITEM_TM140 : (index) >= TMHM_INDEX_TM3 ? (index) - TMHM_INDEX_TM3 + ITEM_TM93 \
                          : (index) >= NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES + NUM_TECHNICAL_MACHINES_2 \
                          ? (index) - NUM_TECHNICAL_MACHINES - NUM_HIDDEN_MACHINES - NUM_TECHNICAL_MACHINES_2 + ITEM_HM_ROCK_CLIMB \
                          : (index) >= NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES ? (index) - NUM_TECHNICAL_MACHINES - NUM_HIDDEN_MACHINES + ITEM_TM51 : (index) + ITEM_TM01)

#define MAX_BAG_ITEM_CAPACITY  99
#define MAX_PC_ITEM_CAPACITY   999
#define MAX_BERRY_CAPACITY     999

#define BAG_ITEM_CAPACITY_DIGITS 3   // Moemon Co-op: stacks of up to MP_BAG_ITEM_CAPACITY (was 2)
#define MP_BAG_ITEM_CAPACITY   999   // Moemon Co-op: a bag stack (MAX_BAG_ITEM_CAPACITY stays for the Pyramid bag's u8s)
#define BERRY_CAPACITY_DIGITS 3
#define MAX_ITEM_DIGITS BERRY_CAPACITY_DIGITS

// Secondary IDs for rods
#define OLD_ROD   0
#define GOOD_ROD  1
#define SUPER_ROD 2

// Secondary IDs for bikes
#define MACH_BIKE 0
#define ACRO_BIKE 1

// Item type IDs (used to determine the exit callback)
#define ITEM_USE_MAIL        0
#define ITEM_USE_PARTY_MENU  1
#define ITEM_USE_FIELD       2
#define ITEM_USE_PBLOCK_CASE 3
#define ITEM_USE_BAG_MENU    4 // No exit callback, stays in bag menu

// Item battle usage IDs (only checked to see if nonzero)
#define ITEM_B_USE_MEDICINE 1
#define ITEM_B_USE_OTHER    2

// Check if the item is one that can be used on a Pokémon.
#define ITEM_HAS_EFFECT(item) (((item) >= ITEM_POTION && (item) <= MAX_BERRY_INDEX) || IS_EREADER_BERRY(item) || IS_TREAT_ITEM(item))

#endif  // GUARD_CONSTANTS_ITEMS_H
