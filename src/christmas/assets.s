# Made by tools/make_assets.py
.section .data.modAssets, "aw", @progbits
.balign 16
christmas:
.balign 4
christmas_start:
    .word   0
    .word   0
    .word   0
.balign 4
.L_christmas_entry:
    .2byte   0x0015
    .2byte   1650
    .2byte   1650
    .2byte   0
.word 0x801C3B66
    .2byte   .L_christmas_cs_rink - .
    .2byte   0
    .2byte   0x0015
    .2byte   1651
    .2byte   1651
    .2byte   0
.word 0x801C3B66
    .2byte   .L_christmas_cs_eve - .
    .2byte   0
    .2byte   0x0015
    .2byte   1652
    .2byte   1652
    .2byte   0
.word 0x801C3B66
    .2byte   .L_christmas_cs_walk - .
    .2byte   0
    .2byte   0x0015
    .2byte   1653
    .2byte   1653
    .2byte   0
.word 0x801C3B66
    .2byte   .L_christmas_cs_visit - .
    .2byte   0
    .2byte   0x0015
    .2byte   1654
    .2byte   1654
    .2byte   0
.word 0x801C3B66
    .2byte   .L_christmas_cs_end - .
    .2byte   0
.L_christmas_complete:
    .2byte   0x0017
    .2byte   0
.word 0x801891D4
    .2byte   0x0005
    .2byte   0
.L_christmas_wait_loop:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_setup_player:
    .2byte   0x002F
    .2byte   0
    .2byte   0
    .2byte   1
    .2byte   0x000F
    .2byte   0
    .2byte   0
    .2byte   8
    .2byte   16
    .2byte   24
    .2byte   32
    .2byte   40
    .2byte   0x001E
    .byte   1
    .byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_setup_message_box:
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_cs_rink:
    .2byte   0x0006
    .2byte   .L_christmas_setup_message_box - .
    .2byte   0x0014
    .byte   1
    .byte   1
.word gChristmasSkaters
    .2byte   .L_christmas_rink_company_23 - .
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasSkaters
    .2byte   .L_christmas_rink_company_24 - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gChristmasSkaters
    .2byte   .L_christmas_rink_company_25 - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gChristmasSkaters
    .2byte   .L_christmas_rink_company_26 - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_company_23:
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_skater_may - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_skater_kent - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_skater_stu - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_company_24:
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_skater_popuri - .
    .2byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_christmas_skater_gray - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_skater_karen - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_skater_kai - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_company_25:
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_skater_mayor_wife - .
    .2byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_christmas_skater_mayor - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_skater_maria - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_skater_harris - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_company_26:
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_skater_santa - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_skater_kent - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_skater_stu - .
    .2byte   0
.L_christmas_rink_wait_for_ice:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0014
    .byte   1
    .byte   1
.word gPlayerOnIce
    .2byte   .L_christmas_rink_start - .
    .2byte   0
    .2byte   0x0014
    .byte   30
    .byte   30
.word 0x80189826
    .2byte   .L_christmas_rink_ice_ahead - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_ice_ahead:
    .2byte   0x0019
    .2byte   31
.word 0x8013D1C8 + 24
    .2byte   .L_christmas_rink_wait_for_ice - .
    .2byte   0
    .2byte   0x0014
    .byte   0
    .byte   0
.word gChristmasSkaters
    .2byte   .L_christmas_rink_wait_for_ice - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_rink_stop_everybody - .
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasSkaters
    .2byte   .L_christmas_rink_popuri_invites - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gChristmasSkaters
    .2byte   .L_christmas_rink_mayor_invites - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber0: .2byte 0
    .2byte   25
    .2byte   0x0006
    .2byte   .L_christmas_rink_invited - .
.L_christmas_rink_popuri_invites:
    .2byte   0x0020
    .2byte   0
christmasNumber1: .2byte 0
    .2byte   26
    .2byte   0x0006
    .2byte   .L_christmas_rink_invited - .
.L_christmas_rink_mayor_invites:
    .2byte   0x0020
    .2byte   0
christmasNumber2: .2byte 0
    .2byte   27
.L_christmas_rink_invited:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0017
    .2byte   31
.word 0x8013D1C8 + 24
    .2byte   0x0006
    .2byte   .L_christmas_rink_everybody_goes_on - .
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_stop_everybody:
    .2byte   0x002B
    .2byte   0
    .2byte   0x0053
    .2byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_rink_everybody_goes_on:
    .2byte   0x0054
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_rink_start:
    .2byte   0x0011
    .byte   0
    .byte   1
.word gSkatingMode
.L_christmas_rink_loop:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0014
    .byte   1
    .byte   4
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk - .
    .2byte   0
    .2byte   0x0014
    .byte   1
    .byte   1
.word gPlayerOnIce
    .2byte   .L_christmas_rink_loop - .
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   0
.word gSkatingMode
    .2byte   0x0006
    .2byte   .L_christmas_rink_wait_for_ice - .
.L_christmas_rink_talk:
    .2byte   0x0006
    .2byte   .L_christmas_rink_stop_everybody - .
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasSkaters
    .2byte   .L_christmas_rink_talk_24 - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gChristmasSkaters
    .2byte   .L_christmas_rink_talk_25 - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gChristmasSkaters
    .2byte   .L_christmas_rink_talk_26 - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_kent_23 - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_stu_23 - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber3: .2byte 0
    .2byte   30
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_kent_23:
    .2byte   0x0020
    .2byte   0
christmasNumber4: .2byte 0
    .2byte   28
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_stu_23:
    .2byte   0x0020
    .2byte   0
christmasNumber5: .2byte 0
    .2byte   29
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_24:
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_gray - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_karen - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_kai - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber6: .2byte 0
    .2byte   31
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_gray:
    .2byte   0x0020
    .2byte   0
christmasNumber7: .2byte 0
    .2byte   32
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_karen:
    .2byte   0x0020
    .2byte   0
christmasNumber8: .2byte 0
    .2byte   33
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_kai:
    .2byte   0x0020
    .2byte   0
christmasNumber9: .2byte 0
    .2byte   34
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_25:
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_mayor - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_maria - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_harris - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber10: .2byte 0
    .2byte   35
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_mayor:
    .2byte   0x0020
    .2byte   0
christmasNumber11: .2byte 0
    .2byte   36
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_maria:
    .2byte   0x0020
    .2byte   0
christmasNumber12: .2byte 0
    .2byte   37
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_harris:
    .2byte   0x0020
    .2byte   0
christmasNumber13: .2byte 0
    .2byte   38
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_26:
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_kent_26 - .
    .2byte   0
    .2byte   0x0014
    .byte   4
    .byte   4
.word gSkaterTalkedTo
    .2byte   .L_christmas_rink_talk_stu_26 - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber14: .2byte 0
    .2byte   39
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_kent_26:
    .2byte   0x0020
    .2byte   0
christmasNumber15: .2byte 0
    .2byte   40
    .2byte   0x0006
    .2byte   .L_christmas_rink_talked - .
.L_christmas_rink_talk_stu_26:
    .2byte   0x0020
    .2byte   0
christmasNumber16: .2byte 0
    .2byte   41
.L_christmas_rink_talked:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   0
.word gSkaterTalkedTo
    .2byte   0x0006
    .2byte   .L_christmas_rink_everybody_goes_on - .
    .2byte   0x0006
    .2byte   .L_christmas_rink_loop - .
.L_christmas_skater_may:
    .2byte   0x002F
    .2byte   31
    .2byte   24
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_first - .
.L_christmas_skater_popuri:
    .2byte   0x002F
    .2byte   31
    .2byte   2
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_first - .
.L_christmas_skater_mayor_wife:
    .2byte   0x002F
    .2byte   31
    .2byte   13
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_first - .
.L_christmas_skater_santa:
    .2byte   0x002F
    .2byte   31
christmasNumber17: .2byte 0
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_first - .
.L_christmas_skater_gray:
    .2byte   0x002F
    .2byte   32
    .2byte   8
    .2byte   1
    .2byte   0x000F
    .2byte   32
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_second - .
.L_christmas_skater_mayor:
    .2byte   0x002F
    .2byte   32
    .2byte   12
    .2byte   1
    .2byte   0x000F
    .2byte   32
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_outer_second - .
.L_christmas_skater_kent:
    .2byte   0x002F
    .2byte   33
    .2byte   21
    .2byte   1
    .2byte   0x000F
    .2byte   33
    .2byte   0
    .2byte   16
    .2byte   16
    .2byte   0
    .2byte   16
    .2byte   16
    .2byte   0x0006
    .2byte   .L_christmas_inner_first - .
.L_christmas_skater_karen:
    .2byte   0x002F
    .2byte   33
    .2byte   5
    .2byte   1
    .2byte   0x000F
    .2byte   33
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_inner_first - .
.L_christmas_skater_maria:
    .2byte   0x002F
    .2byte   33
    .2byte   1
    .2byte   1
    .2byte   0x000F
    .2byte   33
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_inner_first - .
.L_christmas_skater_stu:
    .2byte   0x002F
    .2byte   34
    .2byte   22
    .2byte   1
    .2byte   0x000F
    .2byte   34
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_inner_second - .
.L_christmas_skater_kai:
    .2byte   0x002F
    .2byte   34
    .2byte   11
    .2byte   1
    .2byte   0x000F
    .2byte   34
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_inner_second - .
.L_christmas_skater_harris:
    .2byte   0x002F
    .2byte   34
    .2byte   7
    .2byte   1
    .2byte   0x000F
    .2byte   34
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x0006
    .2byte   .L_christmas_inner_second - .
.L_christmas_outer_first:
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0002
    .2byte   56
    .2byte   0
    .2byte   -16
    .2byte   0x0006
    .2byte   .L_christmas_outer_ring - .
.L_christmas_outer_second:
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0002
    .2byte   56
    .2byte   0
    .2byte   38
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   -3
    .byte   18
    .2byte   0
.L_christmas_outer_ring:
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   -3
    .byte   30
    .2byte   0
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   -3
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   -2
    .byte   0
    .byte   -2
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   -1
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   0
    .byte   16
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   1
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   -2
    .byte   0
    .byte   2
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   3
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   3
    .byte   60
    .2byte   0
    .2byte   0x0003
    .byte   1
    .byte   0
    .byte   3
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   2
    .byte   0
    .byte   2
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   1
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   0
    .byte   16
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   -1
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   2
    .byte   0
    .byte   -2
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   1
    .byte   0
    .byte   -3
    .byte   8
    .2byte   0
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   -3
    .byte   30
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_outer_ring - .
.L_christmas_inner_first:
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0002
    .2byte   14
    .2byte   0
    .2byte   -16
    .2byte   0x0006
    .2byte   .L_christmas_inner_ring - .
.L_christmas_inner_second:
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0002
    .2byte   14
    .2byte   0
    .2byte   -76
    .2byte   0x0004
    .2byte   3
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   4
    .byte   15
    .2byte   0
.L_christmas_inner_ring:
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   4
    .byte   15
    .2byte   0
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   3
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -2
    .byte   0
    .byte   2
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   1
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   0
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -3
    .byte   0
    .byte   -1
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -2
    .byte   0
    .byte   -2
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   -3
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   -4
    .byte   30
    .2byte   0
    .2byte   0x0003
    .byte   1
    .byte   0
    .byte   -3
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   2
    .byte   0
    .byte   -2
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   -1
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   0
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   3
    .byte   0
    .byte   1
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   2
    .byte   0
    .byte   2
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   1
    .byte   0
    .byte   3
    .byte   4
    .2byte   0
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   4
    .byte   15
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_inner_ring - .
.L_christmas_cs_eve:
    .2byte   0x0017
    .2byte   13
.word 0x801891D4
    .2byte   0x0017
    .2byte   14
.word 0x801891D4
    .2byte   0x0017
    .2byte   15
.word 0x801891D4
    .2byte   0x002B
    .2byte   0
    .2byte   0x0058
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0057
    .2byte   0
.word 0x00FEAB70
.word 0x00FEB8F0
    .2byte   0x0059
    .2byte   0
    .2byte   128
    .2byte   8
    .2byte   0x002C
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x0002
    .2byte   -16
    .2byte   0
    .2byte   96
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_eve_mayor - .
    .2byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_christmas_eve_mayor_wife - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_eve_pastor - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_eve_kent - .
    .2byte   0
    .2byte   0x000B
    .2byte   5
    .2byte   .L_christmas_eve_stu - .
    .2byte   0
    .2byte   0x000B
    .2byte   6
    .2byte   .L_christmas_eve_maria - .
    .2byte   0
    .2byte   0x000B
    .2byte   7
    .2byte   .L_christmas_eve_elli - .
    .2byte   0
    .2byte   0x000B
    .2byte   8
    .2byte   .L_christmas_eve_ann - .
    .2byte   0
    .2byte   0x000B
    .2byte   9
    .2byte   .L_christmas_eve_harris - .
    .2byte   0
    .2byte   0x000B
    .2byte   10
    .2byte   .L_christmas_eve_may - .
    .2byte   0
    .2byte   0x000B
    .2byte   11
    .2byte   .L_christmas_eve_rick - .
    .2byte   0
    .2byte   0x000B
    .2byte   12
    .2byte   .L_christmas_eve_jeff - .
    .2byte   0
    .2byte   0x000B
    .2byte   32
    .2byte   .L_christmas_eve_door - .
    .2byte   0
    .2byte   0x0004
    .2byte   40
    .2byte   0x0032
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_face_player:
    .2byte   0x0028
    .2byte   0
    .2byte   0x002A
    .2byte   0
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_eve_said:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0007
    .2byte   0
.L_christmas_eve_looks_ahead:
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_looks_at_us:
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_door:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0014
    .byte   32
    .byte   32
.word 0x80189826
    .2byte   .L_christmas_eve_at_the_door - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_eve_door - .
.L_christmas_eve_at_the_door:
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_ends - .
    .2byte   0
    .2byte   0x002B
    .2byte   0
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   230
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x000B
    .2byte   0
    .2byte   .L_christmas_eve_player_steps_back - .
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_player_steps_back:
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x001C
    .2byte   8
    .byte   4
    .byte   2
    .2byte   0
    .2byte   0x0032
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   0
.word 0x80189826
    .2byte   0x000B
    .2byte   32
    .2byte   .L_christmas_eve_door - .
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_goes_out_with_her:
    .2byte   0x0017
    .2byte   1
.word 0x801891D4
.L_christmas_eve_ends:
    .2byte   0x002B
    .2byte   0
    .2byte   0x0059
    .2byte   0
    .2byte   0
    .2byte   4
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   8
    .2byte   0x0004
    .2byte   40
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x000D
    .2byte   1
    .2byte   0x000D
    .2byte   2
    .2byte   0x000D
    .2byte   3
    .2byte   0x000D
    .2byte   4
    .2byte   0x000D
    .2byte   5
    .2byte   0x000D
    .2byte   6
    .2byte   0x000D
    .2byte   7
    .2byte   0x000D
    .2byte   8
    .2byte   0x000D
    .2byte   9
    .2byte   0x000D
    .2byte   10
    .2byte   0x000D
    .2byte   11
    .2byte   0x000D
    .2byte   12
    .2byte   0x000D
    .2byte   41
    .2byte   0x002C
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_complete - .
.L_christmas_eve_mayor:
    .2byte   0x002F
    .2byte   22
    .2byte   12
    .2byte   1
    .2byte   0x000F
    .2byte   22
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   32
    .2byte   0
    .2byte   -32
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_mayor_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_mayor_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_mayor_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_mayor_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber18: .2byte 0
    .2byte   43
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_mayor_waits - .
.L_christmas_eve_mayor_after:
    .2byte   0x0020
    .2byte   0
christmasNumber19: .2byte 0
    .2byte   44
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   24
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   80
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_mayor_wife:
    .2byte   0x002F
    .2byte   23
    .2byte   13
    .2byte   1
    .2byte   0x000F
    .2byte   23
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   64
    .2byte   0
    .2byte   -32
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_mayor_wife_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_mayor_wife_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_mayor_wife_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_mayor_wife_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber20: .2byte 0
    .2byte   45
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_mayor_wife_waits - .
.L_christmas_eve_mayor_wife_after:
    .2byte   0x0020
    .2byte   0
christmasNumber21: .2byte 0
    .2byte   46
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   40
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   80
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_pastor:
    .2byte   0x002F
    .2byte   24
    .2byte   26
    .2byte   1
    .2byte   0x000F
    .2byte   24
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -16
    .2byte   0
    .2byte   -192
    .2byte   0x001A
    .byte   0
    .byte   0
.L_christmas_eve_pastor_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_pastor_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_pastor_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_pastor_after - .
    .2byte   0
    .2byte   0x003E
    .2byte   0
    .2byte   56
    .2byte   4
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_christmas_eve_concert - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   75
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_pastor_waits - .
.L_christmas_eve_concert:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   74
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0059
    .2byte   0
    .2byte   0
    .2byte   4
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   8
    .2byte   0x003C
    .2byte   0
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x000B
    .2byte   0
    .2byte   .L_christmas_eve_player_listens - .
    .2byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x0006
    .2byte   .L_christmas_eve_pastor_waits - .
.L_christmas_eve_pastor_after:
    .2byte   0x0020
    .2byte   0
christmasNumber22: .2byte 0
    .2byte   47
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_pastor_waits - .
.L_christmas_eve_kent:
    .2byte   0x002F
    .2byte   25
    .2byte   21
    .2byte   1
    .2byte   0x000F
    .2byte   25
    .2byte   0
    .2byte   16
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   32
    .2byte   0
    .2byte   64
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_kent_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_kent_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_kent_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_kent_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber23: .2byte 0
    .2byte   48
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_kent_waits - .
.L_christmas_eve_kent_after:
    .2byte   0x0020
    .2byte   0
christmasNumber24: .2byte 0
    .2byte   49
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_kent_waits - .
.L_christmas_eve_stu:
    .2byte   0x002F
    .2byte   26
    .2byte   22
    .2byte   1
    .2byte   0x000F
    .2byte   26
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   64
    .2byte   0
    .2byte   64
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_stu_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_stu_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_stu_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_stu_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber25: .2byte 0
    .2byte   50
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_stu_waits - .
.L_christmas_eve_stu_after:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   80
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   40
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   32
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_maria:
    .2byte   0x002F
    .2byte   27
    .2byte   1
    .2byte   1
    .2byte   0x000F
    .2byte   27
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -112
    .2byte   0
    .2byte   -192
    .2byte   0x001A
    .byte   0
    .byte   0
.L_christmas_eve_maria_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_maria_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_maria_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_maria_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   81
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_maria_waits - .
.L_christmas_eve_maria_after:
    .2byte   0x0019
    .2byte   26
.word 0x8013D1C8
    .2byte   .L_christmas_eve_maria_good_night - .
    .2byte   0
    .2byte   0x003E
    .2byte   0
    .2byte   56
    .2byte   5
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_christmas_eve_maria_comes_along - .
    .2byte   0
.L_christmas_eve_maria_good_night:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   86
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   24
    .byte   6
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   48
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   24
    .byte   6
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   80
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x0037
    .2byte   0
    .word   1
    .word   9
    .word   0x802F5004
    .2byte   0x0016
    .2byte   0
    .word   3
    .word   9
    .word   0x802F5004
    .2byte   .L_christmas_eve_maria_was_last - .
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_maria_was_last:
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_ends - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_maria_comes_along:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   85
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   0
.word gChristmasCompanion
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_goes_out_with_her - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_maria_plays:
    .2byte   0x0025
    .2byte   58
    .2byte   0x0041
    .2byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0006
    .2byte   .L_christmas_eve_maria_plays - .
.L_christmas_eve_elli:
    .2byte   0x002F
    .2byte   28
    .2byte   3
    .2byte   1
    .2byte   0x000F
    .2byte   28
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -96
    .2byte   0
    .2byte   -128
    .2byte   0x001A
    .byte   7
    .byte   0
.L_christmas_eve_elli_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_elli_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_elli_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   89
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_elli_waits - .
.L_christmas_eve_elli_after:
    .2byte   0x0019
    .2byte   28
.word 0x8013D1C8
    .2byte   .L_christmas_eve_elli_good_night - .
    .2byte   0
    .2byte   0x003E
    .2byte   0
    .2byte   56
    .2byte   6
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_christmas_eve_elli_comes_along - .
    .2byte   0
.L_christmas_eve_elli_good_night:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   93
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   144
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x0037
    .2byte   0
    .word   1
    .word   9
    .word   0x802F5004
    .2byte   0x0016
    .2byte   0
    .word   3
    .word   9
    .word   0x802F5004
    .2byte   .L_christmas_eve_elli_was_last - .
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_elli_was_last:
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_ends - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_comes_along:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   92
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   1
.word gChristmasCompanion
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_goes_out_with_her - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_gets_ready:
    .2byte   0x0025
    .2byte   58
    .2byte   0x0041
    .2byte   0
    .2byte   0x0025
    .2byte   60
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_plays:
    .2byte   0x0025
    .2byte   62
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_stops:
    .2byte   0x0025
    .2byte   60
    .2byte   0x0004
    .2byte   30
    .2byte   0x0025
    .2byte   58
    .2byte   0x0041
    .2byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_elli_in_place:
    .2byte   0x0002
    .2byte   0
    .2byte   0
    .2byte   -128
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann:
    .2byte   0x002F
    .2byte   29
    .2byte   4
    .2byte   1
    .2byte   0x000F
    .2byte   29
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -120
    .2byte   0
    .2byte   -100
    .2byte   0x001A
    .byte   7
    .byte   0
.L_christmas_eve_ann_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_ann_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_ann_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   98
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_ann_waits - .
.L_christmas_eve_ann_after:
    .2byte   0x0019
    .2byte   29
.word 0x8013D1C8
    .2byte   .L_christmas_eve_ann_good_night - .
    .2byte   0
    .2byte   0x003E
    .2byte   0
    .2byte   56
    .2byte   7
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_christmas_eve_ann_comes_along - .
    .2byte   0
.L_christmas_eve_ann_good_night:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   102
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   144
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x0037
    .2byte   0
    .word   1
    .word   9
    .word   0x802F5004
    .2byte   0x0016
    .2byte   0
    .word   3
    .word   9
    .word   0x802F5004
    .2byte   .L_christmas_eve_ann_was_last - .
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_ann_was_last:
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_ends - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_comes_along:
    .2byte   0x0020
    .2byte   0
    .2byte   59
    .2byte   101
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   2
.word gChristmasCompanion
    .2byte   0x000C
    .2byte   32
    .2byte   .L_christmas_eve_goes_out_with_her - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_gets_ready:
    .2byte   0x0025
    .2byte   67
    .2byte   0x0041
    .2byte   0
    .2byte   0x0025
    .2byte   69
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_plays:
    .2byte   0x0025
    .2byte   71
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_stops:
    .2byte   0x0025
    .2byte   69
    .2byte   0x0004
    .2byte   30
    .2byte   0x0025
    .2byte   67
    .2byte   0x0041
    .2byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_ann_in_place:
    .2byte   0x0002
    .2byte   -32
    .2byte   0
    .2byte   -128
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_harris:
    .2byte   0x002F
    .2byte   30
    .2byte   7
    .2byte   1
    .2byte   0x000F
    .2byte   30
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   96
    .2byte   0
    .2byte   -32
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_harris_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_harris_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_harris_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_harris_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber26: .2byte 0
    .2byte   51
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_harris_waits - .
.L_christmas_eve_harris_after:
    .2byte   0x0020
    .2byte   0
christmasNumber27: .2byte 0
    .2byte   52
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   56
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   80
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_may:
    .2byte   0x002F
    .2byte   31
    .2byte   24
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   96
    .2byte   0
    .2byte   64
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_may_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_may_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_may_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_may_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber28: .2byte 0
    .2byte   53
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_may_waits - .
.L_christmas_eve_may_after:
    .2byte   0x0020
    .2byte   0
christmasNumber29: .2byte 0
    .2byte   54
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   56
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   32
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_rick:
    .2byte   0x002F
    .2byte   32
    .2byte   25
    .2byte   1
    .2byte   0x000F
    .2byte   32
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -48
    .2byte   0
    .2byte   64
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_rick_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_rick_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_rick_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_rick_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber30: .2byte 0
    .2byte   55
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_rick_waits - .
.L_christmas_eve_rick_after:
    .2byte   0x0020
    .2byte   0
christmasNumber31: .2byte 0
    .2byte   56
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   16
    .byte   6
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   32
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_jeff:
    .2byte   0x002F
    .2byte   33
    .2byte   9
    .2byte   1
    .2byte   0x000F
    .2byte   33
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -80
    .2byte   0
    .2byte   64
    .2byte   0x001A
    .byte   4
    .byte   0
.L_christmas_eve_jeff_waits:
    .2byte   0x0027
    .2byte   0
    .2byte   32768
    .2byte   .L_christmas_eve_jeff_talks - .
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_jeff_talks:
    .2byte   0x0006
    .2byte   .L_christmas_eve_face_player - .
    .2byte   0x0019
    .2byte   0
    .word   0x802F5000
    .2byte   .L_christmas_eve_jeff_after - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber32: .2byte 0
    .2byte   57
    .2byte   0x0006
    .2byte   .L_christmas_eve_said - .
    .2byte   0x0006
    .2byte   .L_christmas_eve_jeff_waits - .
.L_christmas_eve_jeff_after:
    .2byte   0x0020
    .2byte   0
christmasNumber33: .2byte 0
    .2byte   58
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001C
    .2byte   32
    .byte   6
    .byte   2
    .2byte   0
    .2byte   0x001C
    .2byte   32
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_eve_player_listens:
    .2byte   0x002C
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0002
    .2byte   -64
    .2byte   0
    .2byte   -32
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x000C
    .2byte   1
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   3
    .2byte   .L_christmas_eve_looks_at_us - .
    .2byte   0
    .2byte   0x000C
    .2byte   4
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   5
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_eve_looks_at_us - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_eve_elli_in_place - .
    .2byte   0
    .2byte   0x000C
    .2byte   8
    .2byte   .L_christmas_eve_ann_in_place - .
    .2byte   0
    .2byte   0x000C
    .2byte   9
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   10
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   11
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x000C
    .2byte   12
    .2byte   .L_christmas_eve_looks_ahead - .
    .2byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x000B
    .2byte   41
    .2byte   .L_christmas_eve_concert_plays - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_concert_plays:
    .2byte   0x001B
    .2byte   0
    .2byte   0x0002
    .2byte   -32
    .2byte   0
    .2byte   -128
    .2byte   0x0039
    .byte   255
    .byte   255
    .byte   255
    .byte   255
    .2byte   8
    .2byte   0x003C
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_eve_elli_gets_ready - .
    .2byte   0
    .2byte   0x000C
    .2byte   8
    .2byte   .L_christmas_eve_ann_gets_ready - .
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0057
    .2byte   0
.word 0x00FFA950
.word 0x00FFAF80
    .2byte   0x0059
    .2byte   0
    .2byte   128
    .2byte   128
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_eve_maria_plays - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_eve_elli_plays - .
    .2byte   0
    .2byte   0x000C
    .2byte   8
    .2byte   .L_christmas_eve_ann_plays - .
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_eve_looks_at_us - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_eve_elli_stops - .
    .2byte   0
    .2byte   0x000C
    .2byte   8
    .2byte   .L_christmas_eve_ann_stops - .
    .2byte   0
    .2byte   0x0004
    .2byte   40
    .2byte   0x0057
    .2byte   0
.word 0x00FEAB70
.word 0x00FEB8F0
    .2byte   0x0059
    .2byte   0
    .2byte   128
    .2byte   4
    .2byte   0x000C
    .2byte   1
    .2byte   .L_christmas_eve_mayor_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_eve_mayor_wife_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   3
    .2byte   .L_christmas_eve_pastor_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   4
    .2byte   .L_christmas_eve_kent_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   5
    .2byte   .L_christmas_eve_stu_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_eve_maria_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_eve_elli_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   8
    .2byte   .L_christmas_eve_ann_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   9
    .2byte   .L_christmas_eve_harris_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   10
    .2byte   .L_christmas_eve_may_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   11
    .2byte   .L_christmas_eve_rick_waits - .
    .2byte   0
    .2byte   0x000C
    .2byte   12
    .2byte   .L_christmas_eve_jeff_waits - .
    .2byte   0
    .2byte   0x0017
    .2byte   0
    .word   0x802F5000
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   3
    .byte   32
    .2byte   0
    .2byte   0x000C
    .2byte   0
    .2byte   .L_christmas_eve_player_gets_up - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_eve_player_gets_up:
    .2byte   0x001E
    .byte   1
    .byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x0032
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_cs_walk:
    .2byte   0x0017
    .2byte   31
.word 0x801891D4
    .2byte   0x0057
    .2byte   0
.word 0x00FF6ED0
.word 0x00FF7D80
    .2byte   0x0059
    .2byte   0
    .2byte   128
    .2byte   8
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_walk_girl - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x0002
    .2byte   -184
    .2byte   0
    .2byte   80
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x0039
    .byte   124
    .byte   132
    .byte   188
    .byte   255
    .2byte   6
    .2byte   0x0004
    .2byte   45
    .2byte   0x001C
    .2byte   104
    .byte   4
    .byte   1
    .2byte   0
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_walk_girl:
    .2byte   0x0014
    .byte   1
    .byte   1
.word gChristmasCompanion
    .2byte   .L_christmas_walk_elli - .
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasCompanion
    .2byte   .L_christmas_walk_ann - .
    .2byte   0
    .2byte   0x002F
    .2byte   22
    .2byte   1
    .2byte   1
    .2byte   0x0006
    .2byte   .L_christmas_walk_girl_walks - .
.L_christmas_walk_elli:
    .2byte   0x002F
    .2byte   22
    .2byte   3
    .2byte   1
    .2byte   0x0006
    .2byte   .L_christmas_walk_girl_walks - .
.L_christmas_walk_ann:
    .2byte   0x002F
    .2byte   22
    .2byte   4
    .2byte   1
.L_christmas_walk_girl_walks:
    .2byte   0x000F
    .2byte   22
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x0002
    .2byte   -184
    .2byte   0
    .2byte   48
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0004
    .2byte   46
    .2byte   0x001C
    .2byte   104
    .byte   4
    .byte   1
    .2byte   0
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0014
    .byte   1
    .byte   1
.word gChristmasCompanion
    .2byte   .L_christmas_walk_elli_says - .
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasCompanion
    .2byte   .L_christmas_walk_ann_says - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber34: .2byte 0
    .2byte   59
    .2byte   0x0006
    .2byte   .L_christmas_walk_bells - .
.L_christmas_walk_elli_says:
    .2byte   0x0020
    .2byte   0
christmasNumber35: .2byte 0
    .2byte   60
    .2byte   0x0006
    .2byte   .L_christmas_walk_bells - .
.L_christmas_walk_ann_says:
    .2byte   0x0020
    .2byte   0
christmasNumber36: .2byte 0
    .2byte   61
.L_christmas_walk_bells:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0059
    .2byte   0
    .2byte   32
    .2byte   4
    .2byte   0x0004
    .2byte   20
    .2byte   0x0057
    .2byte   1
.word 0x00FF9DC0
.word 0x00FF9F40
    .2byte   0x0059
    .2byte   1
    .2byte   127
    .2byte   1
    .2byte   0x0004
    .2byte   45
    .2byte   0x000C
    .2byte   0
    .2byte   .L_christmas_walk_player_looks_up - .
    .2byte   0
    .2byte   0x0004
    .2byte   8
    .2byte   0x0025
    .2byte   53
    .2byte   0x0041
    .2byte   0
    .2byte   0x0025
    .2byte   55
    .2byte   0x0004
    .2byte   30
    .2byte   0x0039
    .byte   172
    .byte   164
    .byte   192
    .byte   255
    .2byte   2
    .2byte   0x003C
    .2byte   0
    .2byte   0x0039
    .byte   124
    .byte   132
    .byte   188
    .byte   255
    .2byte   2
    .2byte   0x0059
    .2byte   1
    .2byte   0
    .2byte   1
    .2byte   0x003C
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0014
    .byte   1
    .byte   1
.word gChristmasCompanion
    .2byte   .L_christmas_walk_elli_heard - .
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gChristmasCompanion
    .2byte   .L_christmas_walk_ann_heard - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber37: .2byte 0
    .2byte   65
    .2byte   0x0006
    .2byte   .L_christmas_walk_ends - .
.L_christmas_walk_elli_heard:
    .2byte   0x0020
    .2byte   0
christmasNumber38: .2byte 0
    .2byte   66
    .2byte   0x0006
    .2byte   .L_christmas_walk_ends - .
.L_christmas_walk_ann_heard:
    .2byte   0x0020
    .2byte   0
christmasNumber39: .2byte 0
    .2byte   67
    .2byte   0x0006
    .2byte   .L_christmas_walk_ends - .
.L_christmas_walk_player_looks_up:
    .2byte   0x0025
    .2byte   501
    .2byte   0x0041
    .2byte   0
    .2byte   0x0025
    .2byte   507
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_walk_ends:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   60
    .2byte   0x0059
    .2byte   0
    .2byte   0
    .2byte   4
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   8
    .2byte   0x003C
    .2byte   0
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x0058
    .2byte   1
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x005B
    .2byte   1
    .2byte   0x000D
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_complete - .
.L_christmas_cs_visit:
    .2byte   0x0017
    .2byte   15
.word 0x801891D4
    .2byte   0x0017
    .2byte   31
.word 0x801891D4
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x000B
    .2byte   41
    .2byte   .L_christmas_visit_camera - .
    .2byte   0
    .2byte   0x0019
    .2byte   19
.word 0x8013D1C8 + 28
    .2byte   .L_christmas_visit_player_is_out - .
    .2byte   0
    .2byte   0x0025
    .2byte   482
    .2byte   0x0002
    .2byte   -180
    .2byte   0
    .2byte   -156
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_visit_player_is_out:
    .2byte   0x0002
    .2byte   176
    .2byte   0
    .2byte   -176
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_visit_camera:
    .2byte   0x001B
    .2byte   0
    .2byte   0x0002
    .2byte   -156
    .2byte   0
    .2byte   -130
    .2byte   0x0004
    .2byte   1
    .2byte   0x0039
    .byte   124
    .byte   132
    .byte   188
    .byte   255
    .2byte   8
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x003C
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x0057
    .2byte   0
.word 0x00FF9DC0
.word 0x00FF9F40
    .2byte   0x0059
    .2byte   0
    .2byte   112
    .2byte   2
    .2byte   0x0004
    .2byte   60
    .2byte   0x0059
    .2byte   0
    .2byte   0
    .2byte   4
    .2byte   0x0004
    .2byte   20
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x0003
    .byte   2
    .byte   0
    .byte   4
    .byte   50
    .2byte   0
    .2byte   0x005A
    .2byte   50
    .2byte   96
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_visit_santa - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_visit_camera_to_the_bed:
    .2byte   0x0003
    .byte   -1
    .byte   0
    .byte   -2
    .byte   80
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_visit_santa:
    .2byte   0x002F
    .2byte   22
christmasNumber40: .2byte 0
    .2byte   1
    .2byte   0x000F
    .2byte   22
    .2byte   16
    .2byte   24
    .2byte   24
    .2byte   16
    .2byte   24
    .2byte   24
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0033
    .byte   124
    .byte   132
    .byte   188
    .byte   255
    .2byte   0
    .2byte   0x0002
    .2byte   -48
    .2byte   0
    .2byte   136
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0004
    .2byte   5
    .2byte   0x001C
    .2byte   30
    .byte   4
    .byte   1
    .2byte   0
    .2byte   0x0026
    .2byte   16
    .2byte   0x0004
    .2byte   15
    .2byte   0x001C
    .2byte   24
    .byte   4
    .byte   2
    .2byte   0
    .2byte   0x005A
    .2byte   37
    .2byte   128
    .2byte   0
    .2byte   0x0003
    .byte   0
    .byte   0
    .byte   3
    .byte   2
    .2byte   0
    .2byte   0x0026
    .2byte   16
    .2byte   0x0004
    .2byte   25
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber41: .2byte 0
    .2byte   62
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x001C
    .2byte   32
    .byte   2
    .byte   2
    .2byte   0
    .2byte   0x000C
    .2byte   41
    .2byte   .L_christmas_visit_camera_to_the_bed - .
    .2byte   0
    .2byte   0x001C
    .2byte   76
    .byte   4
    .byte   2
    .2byte   0
    .2byte   0x001A
    .byte   3
    .byte   0
    .2byte   0x0026
    .2byte   16
    .2byte   0x0004
    .2byte   15
    .2byte   0x0019
    .2byte   19
.word 0x8013D1C8 + 28
    .2byte   .L_christmas_visit_empty_bed - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber42: .2byte 0
    .2byte   63
    .2byte   0x0006
    .2byte   .L_christmas_visit_gives - .
.L_christmas_visit_empty_bed:
    .2byte   0x0020
    .2byte   0
christmasNumber43: .2byte 0
    .2byte   64
.L_christmas_visit_gives:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x001A
    .byte   2
    .byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_christmas_visit_gift - .
    .2byte   0
    .2byte   0x0026
    .2byte   48
    .2byte   0x0041
    .2byte   0
    .2byte   0x0026
    .2byte   16
    .2byte   0x0004
    .2byte   20
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   4
    .2byte   0x001C
    .2byte   40
    .byte   0
    .byte   2
    .2byte   0
    .2byte   0x003C
    .2byte   0
    .2byte   0x000D
    .2byte   2
    .2byte   0x000D
    .2byte   41
    .2byte   0x000D
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_complete - .
.L_christmas_visit_gift:
    .2byte   0x0004
    .2byte   62
    .2byte   0x002F
    .2byte   46
    .2byte   93
    .2byte   1
    .2byte   0x000F
    .2byte   46
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0033
    .byte   124
    .byte   132
    .byte   188
    .byte   255
    .2byte   0
    .2byte   0x0002
    .2byte   -140
    .2byte   0
    .2byte   -88
    .2byte   0x0025
    .2byte   99
    .2byte   0x005A
    .2byte   37
    .2byte   96
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_cs_end:
    .2byte   0x0017
    .2byte   15
.word 0x801891D4
    .2byte   0x0017
    .2byte   31
.word 0x801891D4
    .2byte   0x0006
    .2byte   .L_christmas_setup_player - .
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0002
    .2byte   -32
    .2byte   96
    .2byte   -128
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0057
    .2byte   0
.word 0x00FFCE10
.word 0x00FFD490
    .2byte   0x0059
    .2byte   0
    .2byte   128
    .2byte   8
    .2byte   0x000B
    .2byte   1
    .2byte   .L_christmas_end_santa - .
    .2byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_christmas_end_elf_1 - .
    .2byte   0
    .2byte   0x000B
    .2byte   3
    .2byte   .L_christmas_end_elf_2 - .
    .2byte   0
    .2byte   0x000B
    .2byte   4
    .2byte   .L_christmas_end_elf_3 - .
    .2byte   0
    .2byte   0x000B
    .2byte   5
    .2byte   .L_christmas_end_elf_4 - .
    .2byte   0
    .2byte   0x000B
    .2byte   6
    .2byte   .L_christmas_end_elf_5 - .
    .2byte   0
    .2byte   0x000B
    .2byte   7
    .2byte   .L_christmas_end_elf_6 - .
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_christmas_end_elf_1:
    .2byte   0x002F
    .2byte   23
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   23
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   -10
    .2byte   96
    .2byte   166
    .2byte   0x001A
    .byte   5
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_2:
    .2byte   0x002F
    .2byte   24
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   24
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   -13
    .2byte   96
    .2byte   194
    .2byte   0x001A
    .byte   5
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_3:
    .2byte   0x002F
    .2byte   25
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   25
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   -48
    .2byte   96
    .2byte   150
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_4:
    .2byte   0x002F
    .2byte   26
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   26
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x0002
    .2byte   46
    .2byte   0
    .2byte   110
    .2byte   0x001A
    .byte   1
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_5:
    .2byte   0x002F
    .2byte   27
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   27
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   68
    .2byte   96
    .2byte   102
    .2byte   0x001A
    .byte   1
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_6:
    .2byte   0x002F
    .2byte   28
    .2byte   33
    .2byte   1
    .2byte   0x000F
    .2byte   28
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   1
    .2byte   0x0002
    .2byte   -3
    .2byte   0
    .2byte   86
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_elf_gives:
    .2byte   0x001C
    .2byte   20
    .byte   4
    .byte   1
    .2byte   0
    .2byte   0x001A
    .byte   5
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x000B
    .2byte   8
    .2byte   .L_christmas_end_present - .
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x001C
    .2byte   20
    .byte   0
    .byte   1
    .2byte   0
    .2byte   0x001A
    .byte   5
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_present:
    .2byte   0x002F
    .2byte   46
    .2byte   93
    .2byte   1
    .2byte   0x000F
    .2byte   46
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   14
    .2byte   96
    .2byte   152
    .2byte   0x0025
    .2byte   99
    .2byte   0x005A
    .2byte   37
    .2byte   96
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_jumps_left:
    .2byte   0x0025
    .2byte   38
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_jumps_right:
    .2byte   0x0025
    .2byte   36
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_stands:
    .2byte   0x0026
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_wait_loop - .
.L_christmas_end_santa:
    .2byte   0x002F
    .2byte   22
christmasNumber44: .2byte 0
    .2byte   1
    .2byte   0x000F
    .2byte   22
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0
    .2byte   8
    .2byte   8
    .2byte   0x001E
    .byte   1
    .byte   0
    .2byte   0x0047
    .2byte   0
    .2byte   0x0002
    .2byte   -70
    .2byte   96
    .2byte   130
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x0039
    .byte   152
    .byte   164
    .byte   216
    .byte   255
    .2byte   4
    .2byte   0x0004
    .2byte   50
    .2byte   0x001C
    .2byte   80
    .byte   6
    .byte   1
    .2byte   0
    .2byte   0x001A
    .byte   7
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber45: .2byte 0
    .2byte   202
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   15
    .2byte   0x0020
    .2byte   0
christmasNumber46: .2byte 0
    .2byte   203
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001A
    .byte   1
    .byte   0
    .2byte   0x0026
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x0020
    .2byte   0
christmasNumber47: .2byte 0
    .2byte   204
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_end_elf_gives - .
    .2byte   0
    .2byte   0x0004
    .2byte   75
    .2byte   0x0020
    .2byte   0
christmasNumber48: .2byte 0
    .2byte   205
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0020
    .2byte   0
christmasNumber49: .2byte 0
    .2byte   206
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0020
    .2byte   0
christmasNumber50: .2byte 0
    .2byte   207
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x001A
    .byte   7
    .byte   0
    .2byte   0x0026
    .2byte   32
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   3
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   4
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   5
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0020
    .2byte   0
christmasNumber51: .2byte 0
    .2byte   208
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0026
    .2byte   0
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x000C
    .2byte   3
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x000C
    .2byte   4
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x000C
    .2byte   5
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_end_stands - .
    .2byte   0
    .2byte   0x0004
    .2byte   20
    .2byte   0x0019
    .2byte   20
.word 0x8013D1C8 + 28
    .2byte   .L_christmas_end_found - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber52: .2byte 0
    .2byte   211
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0020
    .2byte   0
christmasNumber53: .2byte 0
    .2byte   212
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_end_good_night - .
.L_christmas_end_found:
    .2byte   0x0020
    .2byte   0
christmasNumber54: .2byte 0
    .2byte   209
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0020
    .2byte   0
christmasNumber55: .2byte 0
    .2byte   210
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
.L_christmas_end_good_night:
    .2byte   0x0004
    .2byte   30
    .2byte   0x0026
    .2byte   40
    .2byte   0x000C
    .2byte   2
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   3
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   4
    .2byte   .L_christmas_end_jumps_left - .
    .2byte   0
    .2byte   0x000C
    .2byte   5
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x000C
    .2byte   6
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x000C
    .2byte   7
    .2byte   .L_christmas_end_jumps_right - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
christmasNumber56: .2byte 0
    .2byte   213
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   60
    .2byte   0x0059
    .2byte   0
    .2byte   64
    .2byte   2
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   2
    .2byte   0x003C
    .2byte   0
    .2byte   0x000D
    .2byte   2
    .2byte   0x000D
    .2byte   3
    .2byte   0x000D
    .2byte   4
    .2byte   0x000D
    .2byte   5
    .2byte   0x000D
    .2byte   6
    .2byte   0x000D
    .2byte   7
    .2byte   0x000D
    .2byte   8
    .2byte   0x000D
    .2byte   0
    .2byte   0x0017
    .2byte   8
.word 0x801891D4
    .2byte   0x0004
    .2byte   20
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   255
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   0
    .2byte   -9
    .2byte   352
    .2byte   0
    .2byte   0x004D
    .2byte   0
christmasNumber57: .2byte 0
    .2byte   214
    .2byte   0x005C
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   255
    .2byte   0
    .2byte   0x0004
    .2byte   15
    .2byte   0x005C
    .2byte   0
    .byte   255
    .byte   255
    .byte   255
    .byte   255
    .2byte   8
    .2byte   0
    .2byte   0x0004
    .2byte   150
    .2byte   0x005C
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   4
    .2byte   0
    .2byte   0x0004
    .2byte   70
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0059
    .2byte   0
    .2byte   0
    .2byte   1
    .2byte   0x0022
    .2byte   0
    .2byte   64
    .2byte   -9
    .2byte   352
    .2byte   0
    .2byte   0x004D
    .2byte   0
christmasNumber58: .2byte 0
    .2byte   215
    .2byte   0x005C
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   255
    .2byte   0
    .2byte   0x0004
    .2byte   15
    .2byte   0x005C
    .2byte   0
    .byte   255
    .byte   255
    .byte   255
    .byte   255
    .2byte   8
    .2byte   0
    .2byte   0x0004
    .2byte   150
    .2byte   0x005C
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   4
    .2byte   0
    .2byte   0x0004
    .2byte   70
    .2byte   0x0023
    .2byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0058
    .2byte   0
    .2byte   1
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0006
    .2byte   .L_christmas_complete - .
christmas_end:
.balign 4
.balign 4
christmasEnd:
.globl _christmasSegmentRomStart
.set _christmasSegmentRomStart, christmas + 0xbf000000
.globl _christmasSegmentRomEnd
.set _christmasSegmentRomEnd, christmasEnd + 0xbf000000
.balign 16
snowballFight:
.balign 4
snowballFight_start:
    .word   0
.balign 4
.L_snowballFight_entry:
    .2byte   0x0015
    .2byte   1701
    .2byte   1701
    .2byte   0
.word 0x801C3B66
    .2byte   .L_snowballFight_cs_fight - .
    .2byte   0
.L_snowballFight_cs_invitation:
    .2byte   0x0006
    .2byte   .L_snowballFight_setup_message_box - .
    .2byte   0x0017
    .2byte   12
.word 0x801891D4
    .2byte   0x0017
    .2byte   13
.word 0x801891D4
    .2byte   0x000B
    .2byte   1
    .2byte   .L_snowballFight_kent_comes - .
    .2byte   0
    .2byte   0x000B
    .2byte   2
    .2byte   .L_snowballFight_stu_comes - .
    .2byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_setup_player - .
    .2byte   0x0002
    .2byte   -352
    .2byte   0
    .2byte   -16
    .2byte   0x001A
    .byte   0
    .byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x001D
    .2byte   0
    .byte   255
    .byte   7
    .2byte   0
    .2byte   0x0045
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   0
.word 0x8021E6D0
    .2byte   0x0004
    .2byte   60
    .2byte   0x003E
    .2byte   0
snowballFightNumber0: .2byte 0
    .2byte   0
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_snowballFight_lets_go - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber1: .2byte 0
    .2byte   2
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x000C
    .2byte   1
    .2byte   .L_snowballFight_kent_goes - .
    .2byte   0
    .2byte   0x000C
    .2byte   2
    .2byte   .L_snowballFight_stu_goes - .
    .2byte   0
    .2byte   0x0004
    .2byte   60
    .2byte   0x0032
    .2byte   0
    .2byte   0x0018
    .2byte   12
.word 0x801891D4
    .2byte   0x0018
    .2byte   13
.word 0x801891D4
    .2byte   0x0004
    .2byte   60
    .2byte   0x0017
    .2byte   0
.word 0x801891D4
    .2byte   0x0005
    .2byte   0
.L_snowballFight_lets_go:
    .2byte   0x0020
    .2byte   0
snowballFightNumber2: .2byte 0
    .2byte   3
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   8
    .2byte   0x003C
    .2byte   0
    .2byte   0x0004
    .2byte   2
    .2byte   0x0017
    .2byte   1
.word 0x801891D4
    .2byte   0x0017
    .2byte   0
.word 0x801891D4
    .2byte   0x0005
    .2byte   0
.L_snowballFight_kent_comes:
    .2byte   0x002F
    .2byte   30
    .2byte   21
    .2byte   1
    .2byte   0x000F
    .2byte   30
    .2byte   0
    .2byte   8
    .2byte   16
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -544
    .2byte   0
    .2byte   144
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0004
    .2byte   10
    .2byte   0x0024
    .2byte   40
    .byte   6
    .byte   4
    .2byte   0
    .2byte   0x0024
    .2byte   25
    .byte   4
    .byte   4
    .2byte   0
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_wait_loop - .
.L_snowballFight_stu_comes:
    .2byte   0x002F
    .2byte   31
    .2byte   22
    .2byte   1
    .2byte   0x000F
    .2byte   31
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   0x001E
    .byte   0
    .byte   0
    .2byte   0x002E
    .2byte   0
    .2byte   0x0002
    .2byte   -544
    .2byte   0
    .2byte   160
    .2byte   0x001A
    .byte   6
    .byte   0
    .2byte   0x0004
    .2byte   16
    .2byte   0x001C
    .2byte   52
    .byte   6
    .byte   3
    .2byte   0
    .2byte   0x001C
    .2byte   34
    .byte   4
    .byte   3
    .2byte   0
    .2byte   0x001A
    .byte   4
    .byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_wait_loop - .
.L_snowballFight_kent_goes:
    .2byte   0x0024
    .2byte   25
    .byte   0
    .byte   4
    .2byte   0
    .2byte   0x0024
    .2byte   42
    .byte   2
    .byte   4
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_snowballFight_stu_goes:
    .2byte   0x001C
    .2byte   34
    .byte   0
    .byte   3
    .2byte   0
    .2byte   0x001C
    .2byte   52
    .byte   2
    .byte   3
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_snowballFight_cs_fight:
    .2byte   0x0006
    .2byte   .L_snowballFight_setup_message_box - .
    .2byte   0x0017
    .2byte   12
.word 0x801891D4
    .2byte   0x0017
    .2byte   13
.word 0x801891D4
    .2byte   0x0058
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0057
    .2byte   0
.word 0x00FE9040
.word 0x00FEAB70
    .2byte   0x0059
    .2byte   0
    .2byte   112
    .2byte   8
    .2byte   0x000B
    .2byte   1
    .2byte   .L_snowballFight_fight_player - .
    .2byte   0
    .2byte   0x0004
    .2byte   2
    .2byte   0x0011
    .byte   0
    .byte   1
.word gSnowballState
    .2byte   0x0004
    .2byte   8
    .2byte   0x002B
    .2byte   0
    .2byte   0x0039
    .byte   255
    .byte   255
    .byte   255
    .byte   255
    .2byte   8
    .2byte   0x0004
    .2byte   40
.L_snowballFight_ask_ready:
    .2byte   0x003E
    .2byte   0
snowballFightNumber3: .2byte 0
    .2byte   1
    .2byte   0x003F
    .2byte   0
    .2byte   0x0040
    .2byte   0
    .2byte   0
    .2byte   0
    .2byte   .L_snowballFight_say_round - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber4: .2byte 0
    .2byte   6
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_ask_ready - .
.L_snowballFight_say_round:
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSnowballRound
    .2byte   .L_snowballFight_say_round_2 - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSnowballRound
    .2byte   .L_snowballFight_say_round_3 - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber5: .2byte 0
    .2byte   7
    .2byte   0x0006
    .2byte   .L_snowballFight_play - .
.L_snowballFight_say_round_2:
    .2byte   0x0020
    .2byte   0
snowballFightNumber6: .2byte 0
    .2byte   8
    .2byte   0x0006
    .2byte   .L_snowballFight_play - .
.L_snowballFight_say_round_3:
    .2byte   0x0020
    .2byte   0
snowballFightNumber7: .2byte 0
    .2byte   9
.L_snowballFight_play:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x002C
    .2byte   0
    .2byte   0x005A
    .2byte   10
    .2byte   128
    .2byte   0
    .2byte   0x0011
    .byte   0
    .byte   4
.word gSnowballState
.L_snowballFight_while_playing:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0014
    .byte   4
    .byte   4
.word gSnowballState
    .2byte   .L_snowballFight_while_playing - .
    .2byte   0
    .2byte   0x0004
    .2byte   30
    .2byte   0x0014
    .byte   1
    .byte   3
.word gSnowballWinner
    .2byte   .L_snowballFight_game_over - .
    .2byte   0
    .2byte   0x0014
    .byte   1
    .byte   1
.word gSnowballRoundWinner
    .2byte   .L_snowballFight_round_for_you - .
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSnowballRoundWinner
    .2byte   .L_snowballFight_round_for_boys - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber8: .2byte 0
    .2byte   12
    .2byte   0x0006
    .2byte   .L_snowballFight_next_round - .
.L_snowballFight_round_for_you:
    .2byte   0x0020
    .2byte   0
snowballFightNumber9: .2byte 0
    .2byte   10
    .2byte   0x0006
    .2byte   .L_snowballFight_next_round - .
.L_snowballFight_round_for_boys:
    .2byte   0x0020
    .2byte   0
snowballFightNumber10: .2byte 0
    .2byte   11
.L_snowballFight_next_round:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   16
    .2byte   0x0004
    .2byte   20
    .2byte   0x0011
    .byte   0
    .byte   2
.word gSnowballState
    .2byte   0x0004
    .2byte   6
    .2byte   0x002B
    .2byte   0
    .2byte   0x0039
    .byte   255
    .byte   255
    .byte   255
    .byte   255
    .2byte   16
    .2byte   0x0004
    .2byte   20
    .2byte   0x0006
    .2byte   .L_snowballFight_say_round - .
.L_snowballFight_game_over:
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSnowballWinner
    .2byte   .L_snowballFight_boys_win - .
    .2byte   0
    .2byte   0x0014
    .byte   3
    .byte   3
.word gSnowballWinner
    .2byte   .L_snowballFight_even - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber11: .2byte 0
    .2byte   13
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber12: .2byte 0
    .2byte   14
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0014
    .byte   2
    .byte   2
.word gSnowballPrize
    .2byte   .L_snowballFight_no_room - .
    .2byte   0
    .2byte   0x005A
    .2byte   84
    .2byte   128
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   1
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   0
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber13: .2byte 0
    .2byte   15
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_setup_message_box - .
    .2byte   0x0006
    .2byte   .L_snowballFight_clue - .
.L_snowballFight_no_room:
    .2byte   0x0020
    .2byte   0
snowballFightNumber14: .2byte 0
    .2byte   16
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_clue - .
.L_snowballFight_boys_win:
    .2byte   0x0020
    .2byte   0
snowballFightNumber15: .2byte 0
    .2byte   17
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber16: .2byte 0
    .2byte   18
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0006
    .2byte   .L_snowballFight_clue - .
.L_snowballFight_even:
    .2byte   0x0020
    .2byte   0
snowballFightNumber17: .2byte 0
    .2byte   19
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
.L_snowballFight_clue:
    .2byte   0x0019
    .2byte   20
.word 0x8013D1C8 + 28
    .2byte   .L_snowballFight_clue_found - .
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber18: .2byte 0
    .2byte   20
    .2byte   0x0006
    .2byte   .L_snowballFight_goodbye - .
.L_snowballFight_clue_found:
    .2byte   0x0020
    .2byte   0
snowballFightNumber19: .2byte 0
    .2byte   21
.L_snowballFight_goodbye:
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber20: .2byte 0
    .2byte   22
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0020
    .2byte   0
snowballFightNumber21: .2byte 0
    .2byte   23
    .2byte   0x0021
    .2byte   0
    .2byte   0x0023
    .2byte   0
    .2byte   0x0039
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   8
    .2byte   0x0004
    .2byte   40
    .2byte   0x0058
    .2byte   0
    .2byte   8
    .2byte   0
    .2byte   0x005B
    .2byte   0
    .2byte   0x0018
    .2byte   12
.word 0x801891D4
    .2byte   0x0018
    .2byte   13
.word 0x801891D4
    .2byte   0x0004
    .2byte   2
    .2byte   0x0017
    .2byte   0
.word 0x801891D4
    .2byte   0x0005
    .2byte   0
.L_snowballFight_fight_player:
    .2byte   0x0006
    .2byte   .L_snowballFight_setup_player - .
    .2byte   0x0002
    .2byte   -112
    .2byte   0
    .2byte   0
    .2byte   0x0004
    .2byte   1
    .2byte   0x0032
    .2byte   0
    .2byte   0x0005
    .2byte   0
.L_snowballFight_wait_loop:
    .2byte   0x0004
    .2byte   1
    .2byte   0x0006
    .2byte   .L_snowballFight_wait_loop - .
.L_snowballFight_setup_player:
    .2byte   0x002F
    .2byte   0
    .2byte   0
    .2byte   1
    .2byte   0x000F
    .2byte   0
    .2byte   0
    .2byte   8
    .2byte   16
    .2byte   24
    .2byte   32
    .2byte   40
    .2byte   0x001E
    .byte   1
    .byte   0
    .2byte   0x0007
    .2byte   0
.L_snowballFight_setup_message_box:
    .2byte   0x0061
    .2byte   -4
    .byte   0
    .byte   0
    .2byte   0
    .2byte   0x0042
    .2byte   0
    .byte   0
    .byte   0
    .byte   0
    .byte   0
    .2byte   0x0022
    .2byte   0
    .2byte   24
    .2byte   -64
    .2byte   352
    .2byte   0
    .2byte   0x0007
    .2byte   0
snowballFight_end:
.balign 4
.balign 4
snowballFightEnd:
.globl _snowballFightSegmentRomStart
.set _snowballFightSegmentRomStart, snowballFight + 0xbf000000
.globl _snowballFightSegmentRomEnd
.set _snowballFightSegmentRomEnd, snowballFightEnd + 0xbf000000
christmasGame11_56: .incbin "assets/christmasGame11_56.bin"
christmasGame11_94: .incbin "assets/christmasGame11_94.bin"
christmasGame63_157: .incbin "assets/christmasGame63_157.bin"
christmasGame63_373: .incbin "assets/christmasGame63_373.bin"
christmasGame63_380: .incbin "assets/christmasGame63_380.bin"
christmasGame13_76: .incbin "assets/christmasGame13_76.bin"
christmasGame6_206: .incbin "assets/christmasGame6_206.bin"
christmasGame21_75: .incbin "assets/christmasGame21_75.bin"
christmasGame33_26: .incbin "assets/christmasGame33_26.bin"
christmasGame39_24: .incbin "assets/christmasGame39_24.bin"
christmasGame8_45: .incbin "assets/christmasGame8_45.bin"
christmasGame8_54: .incbin "assets/christmasGame8_54.bin"
christmasGame8_55: .incbin "assets/christmasGame8_55.bin"
.balign 16
christmasText: .incbin "assets/christmasText.bin"
christmasTextEnd:
.globl _christmasTextSegmentRomStart
.set _christmasTextSegmentRomStart, christmasText + 0xbf000000
.globl _christmasTextSegmentRomEnd
.set _christmasTextSegmentRomEnd, christmasTextEnd + 0xbf000000
.balign 16
christmasTextIndex: .incbin "assets/christmasTextIndex.bin"
christmasTextIndexEnd:
.globl _christmasTextIndexSegmentRomStart
.set _christmasTextIndexSegmentRomStart, christmasTextIndex + 0xbf000000
.globl _christmasTextIndexSegmentRomEnd
.set _christmasTextIndexSegmentRomEnd, christmasTextIndexEnd + 0xbf000000
.balign 16
snowballText: .incbin "assets/snowballText.bin"
snowballTextEnd:
.globl _snowballTextSegmentRomStart
.set _snowballTextSegmentRomStart, snowballText + 0xbf000000
.globl _snowballTextSegmentRomEnd
.set _snowballTextSegmentRomEnd, snowballTextEnd + 0xbf000000
.balign 16
snowballTextIndex: .incbin "assets/snowballTextIndex.bin"
snowballTextIndexEnd:
.globl _snowballTextIndexSegmentRomStart
.set _snowballTextIndexSegmentRomStart, snowballTextIndex + 0xbf000000
.globl _snowballTextIndexSegmentRomEnd
.set _snowballTextIndexSegmentRomEnd, snowballTextIndexEnd + 0xbf000000
.balign 16
snowballDialogue: .incbin "assets/snowballDialogue.bin"
snowballDialogueEnd:
.globl _snowballDialogueSegmentRomStart
.set _snowballDialogueSegmentRomStart, snowballDialogue + 0xbf000000
.globl _snowballDialogueSegmentRomEnd
.set _snowballDialogueSegmentRomEnd, snowballDialogueEnd + 0xbf000000
.balign 16
snowballDialogueIndex: .incbin "assets/snowballDialogueIndex.bin"
snowballDialogueIndexEnd:
.globl _snowballDialogueIndexSegmentRomStart
.set _snowballDialogueIndexSegmentRomStart, snowballDialogueIndex + 0xbf000000
.globl _snowballDialogueIndexSegmentRomEnd
.set _snowballDialogueIndexSegmentRomEnd, snowballDialogueIndexEnd + 0xbf000000
santaTextureOwn: .incbin "assets/santaTexture.bin"
.globl _santaTextureSegmentRomStart
.set _santaTextureSegmentRomStart, santaTexture + 0xbf000000
.globl _santaTextureSegmentRomEnd
.set _santaTextureSegmentRomEnd, santaTextureEnd + 0xbf000000
.balign 16
santaAssetsIndex: .incbin "assets/santaAssetsIndex.bin"
santaAssetsIndexEnd:
.globl _santaAssetsIndexSegmentRomStart
.set _santaAssetsIndexSegmentRomStart, santaAssetsIndex + 0xbf000000
.globl _santaAssetsIndexSegmentRomEnd
.set _santaAssetsIndexSegmentRomEnd, santaAssetsIndexEnd + 0xbf000000
.balign 16
santaSpritesheetIndex: .incbin "assets/santaSpritesheetIndex.bin"
santaSpritesheetIndexEnd:
.globl _santaSpritesheetIndexSegmentRomStart
.set _santaSpritesheetIndexSegmentRomStart, santaSpritesheetIndex + 0xbf000000
.globl _santaSpritesheetIndexSegmentRomEnd
.set _santaSpritesheetIndexSegmentRomEnd, santaSpritesheetIndexEnd + 0xbf000000
snowballTextureOwn: .incbin "assets/snowballTexture.bin"
.globl _snowballTextureSegmentRomStart
.set _snowballTextureSegmentRomStart, snowballTexture + 0xbf000000
.globl _snowballTextureSegmentRomEnd
.set _snowballTextureSegmentRomEnd, snowballTextureEnd + 0xbf000000
.balign 16
snowballAssetsIndex: .incbin "assets/snowballAssetsIndex.bin"
snowballAssetsIndexEnd:
.globl _snowballAssetsIndexSegmentRomStart
.set _snowballAssetsIndexSegmentRomStart, snowballAssetsIndex + 0xbf000000
.globl _snowballAssetsIndexSegmentRomEnd
.set _snowballAssetsIndexSegmentRomEnd, snowballAssetsIndexEnd + 0xbf000000
.balign 16
snowballSpritesheetIndex: .incbin "assets/snowballSpritesheetIndex.bin"
snowballSpritesheetIndexEnd:
.globl _snowballSpritesheetIndexSegmentRomStart
.set _snowballSpritesheetIndexSegmentRomStart, snowballSpritesheetIndex + 0xbf000000
.globl _snowballSpritesheetIndexSegmentRomEnd
.set _snowballSpritesheetIndexSegmentRomEnd, snowballSpritesheetIndexEnd + 0xbf000000
santaTunnelMapOwn: .incbin "assets/santaTunnelMap.bin"
.globl _santaTunnelMapSegmentRomStart
.set _santaTunnelMapSegmentRomStart, santaTunnelMap + 0xbf000000
.globl _santaTunnelMapSegmentRomEnd
.set _santaTunnelMapSegmentRomEnd, santaTunnelMapEnd + 0xbf000000
santaVillageMapOwn: .incbin "assets/santaVillageMap.bin"
.globl _santaVillageMapSegmentRomStart
.set _santaVillageMapSegmentRomStart, santaVillageMap + 0xbf000000
.globl _santaVillageMapSegmentRomEnd
.set _santaVillageMapSegmentRomEnd, santaVillageMapEnd + 0xbf000000
santaWorkshopMapOwn: .incbin "assets/santaWorkshopMap.bin"
.globl _santaWorkshopMapSegmentRomStart
.set _santaWorkshopMapSegmentRomStart, santaWorkshopMap + 0xbf000000
.globl _santaWorkshopMapSegmentRomEnd
.set _santaWorkshopMapSegmentRomEnd, santaWorkshopMapEnd + 0xbf000000
santaHouseMapOwn: .incbin "assets/santaHouseMap.bin"
.globl _santaHouseMapSegmentRomStart
.set _santaHouseMapSegmentRomStart, santaHouseMap + 0xbf000000
.globl _santaHouseMapSegmentRomEnd
.set _santaHouseMapSegmentRomEnd, santaHouseMapEnd + 0xbf000000
squareWinterOvalMapOwn: .incbin "assets/squareWinterOvalMap.bin"
.globl _squareWinterOvalMapSegmentRomStart
.set _squareWinterOvalMapSegmentRomStart, squareWinterOvalMap + 0xbf000000
.globl _squareWinterOvalMapSegmentRomEnd
.set _squareWinterOvalMapSegmentRomEnd, squareWinterOvalMapEnd + 0xbf000000
santaPortraitsTextureOwn: .incbin "assets/santaPortraitsTexture.bin"
.globl _santaPortraitsTextureSegmentRomStart
.set _santaPortraitsTextureSegmentRomStart, santaPortraitsTexture + 0xbf000000
.globl _santaPortraitsTextureSegmentRomEnd
.set _santaPortraitsTextureSegmentRomEnd, santaPortraitsTextureEnd + 0xbf000000
.balign 16
santaPortraitsAssetsIndex: .incbin "assets/santaPortraitsAssetsIndex.bin"
santaPortraitsAssetsIndexEnd:
.globl _santaPortraitsAssetsIndexSegmentRomStart
.set _santaPortraitsAssetsIndexSegmentRomStart, santaPortraitsAssetsIndex + 0xbf000000
.globl _santaPortraitsAssetsIndexSegmentRomEnd
.set _santaPortraitsAssetsIndexSegmentRomEnd, santaPortraitsAssetsIndexEnd + 0xbf000000
.balign 16
santaPortraitsSpritesheetIndex: .incbin "assets/santaPortraitsSpritesheetIndex.bin"
santaPortraitsSpritesheetIndexEnd:
.globl _santaPortraitsSpritesheetIndexSegmentRomStart
.set _santaPortraitsSpritesheetIndexSegmentRomStart, santaPortraitsSpritesheetIndex + 0xbf000000
.globl _santaPortraitsSpritesheetIndexSegmentRomEnd
.set _santaPortraitsSpritesheetIndexSegmentRomEnd, santaPortraitsSpritesheetIndexEnd + 0xbf000000
.balign 16
.globl modRomCopies
modRomCopies:
.word 0xefcfe, santaWorkshopMap + 59, 25, 0
.word 0xf22d6, santaWorkshopMap + 131, 30, 0
.word 0xf341a, squareWinterOvalMap + 76365, 25, 0
.word 0x17828d, santaTexture + 95173, 102, 0
.word 0x1aad86, santaTexture + 73726, 130, 0
.word 0x1aad86, santaTexture + 119614, 130, 0
.word 0x1aadb0, santaTexture + 149248, 88, 0
.word 0x1aadc4, santaTexture + 137844, 68, 0
.word 0x1aadd1, santaTexture + 6873, 55, 0
.word 0x1aadd1, santaTexture + 202993, 55, 0
.word 0x1b9d4f, santaVillageMap + 60019, 25, 0
.word 0x1b9d4f, santaVillageMap + 61555, 25, 0
.word 0x1d0000, santaTexture + 9048, 48, 0
.word 0x1d0000, santaTexture + 105184, 48, 0
.word 0x1d0000, santaTexture + 117192, 48, 0
.word 0x1d0000, santaTexture + 160624, 48, 0
.word 0x1d0000, santaTexture + 184192, 48, 0
.word 0x222c4e, santaTexture + 5070, 58, 0
.word 0x222c4e, santaTexture + 40758, 58, 0
.word 0x222c4e, santaTexture + 125582, 58, 0
.word 0x222c4e, santaTexture + 143878, 58, 0
.word 0x222c4e, santaTexture + 147478, 58, 0
.word 0x222c4e, santaTexture + 156566, 58, 0
.word 0x222c4e, santaTexture + 201190, 58, 0
.word 0x222c4e, santaTexture + 219342, 58, 0
.word 0x222c4e, santaTexture + 225254, 58, 0
.word 0x222c4e, santaTexture + 231550, 58, 0
.word 0x222c58, santaTexture + 145688, 48, 0
.word 0x222c5b, santaTexture + 16083, 45, 0
.word 0x24d1a4, santaWorkshopMap + 16590, 41, 0
.word 0x301624, snowballTexture + 13548, 48, 0
.word 0x39ae18, snowballTexture + 12680, 26, 0
.word 0x3d4108, santaWorkshopMap + 45916, 46, 0
.word 0x3d4108, santaWorkshopMap + 47612, 46, 0
.word 0x3d4108, santaWorkshopMap + 47748, 46, 0
.word 0x3d4108, santaWorkshopMap + 47884, 46, 0
.word 0x3d4108, santaHouseMap + 40464, 46, 0
.word 0x3d4108, santaHouseMap + 40600, 46, 0
.word 0x3ed664, snowballTexture + 12732, 26, 0
.word 0x40cc1c, santaTexture + 237908, 55, 0
.word 0x40ccff, santaTexture + 238135, 39, 0
.word 0x40cf0f, santaTexture + 238663, 25, 0
.word 0x483c57, santaTexture + 240855, 110, 0
.word 0x483c57, santaVillageMap + 29355, 197, 0
.word 0x503872, santaTexture + 238094, 38, 0
.word 0x5f5428, snowballTexture + 13068, 32, 0
.word 0x5f5435, snowballTexture + 13141, 47, 0
.word 0x6f8a98, santaHouseMap + 29708, 24, 0
.word 0x6f8aa6, santaHouseMap + 19442, 27, 0
.word 0x71c23e, santaHouseMap + 21234, 274, 0
.word 0x7fd184, santaPortraitsTexture + 3524, 38, 0
.word 0x801c89, santaVillageMap + 10541, 27, 0
.word 0x801c8a, santaVillageMap + 9590, 26, 0
.word 0x805560, squareWinterOvalMap + 54480, 2048, 0
.word 0x8146a8, squareWinterOvalMap + 44040, 128, 0
.word 0x81b80e, santaVillageMap + 2382, 25, 0
.word 0x81b8e4, squareWinterOvalMap + 1744, 35, 0
.word 0x81b9ac, santaWorkshopMap + 1208, 50, 0
.word 0x834d70, santaVillageMap + 73212, 512, 0
.word 0x836b64, santaTunnelMap + 2072, 24, 0
.word 0x848458, squareWinterOvalMap + 65272, 67, 0
.word 0x849880, santaTunnelMap + 392, 43, 0
.word 0x84f400, santaVillageMap + 2600, 38, 0
.word 0x8512a0, santaTunnelMap + 6263, 133, 0
.word 0x85780c, santaVillageMap + 2248, 27, 0
.word 0x857838, santaHouseMap + 448, 43, 0
.word 0x879c73, squareWinterOvalMap + 37691, 87, 0
.word 0x88db78, santaVillageMap + 74764, 512, 0
.word 0x88dd80, santaVillageMap + 73732, 1024, 0
.word 0x88f25f, santaVillageMap + 495, 31, 0
.word 0x88f265, santaWorkshopMap + 275, 25, 0
.word 0x88f307, santaWorkshopMap + 421, 25, 0
.word 0x88f4e0, squareWinterOvalMap + 76434, 28, 0
.word 0x88f85c, santaVillageMap + 2652, 43, 0
.word 0x8d6876, squareWinterOvalMap + 1550, 25, 0
.word 0x8ed958, squareWinterOvalMap + 98, 30, 0
.word 0x9061e8, santaWorkshopMap + 948, 87, 0
.word 0x906478, santaVillageMap + 3220, 43, 0
.word 0x94d7dd, santaWorkshopMap + 239, 25, 0
.word 0x94db58, santaTunnelMap + 648, 28, 0
.word 0x94dfb8, squareWinterOvalMap + 2464, 31, 0
.word 0x9620af, santaHouseMap + 711, 32, 0
.word 0x98a5af, santaWorkshopMap + 903, 39, 0
.word 0x99fa4d, santaHouseMap + 59, 25, 0
.word 0x99fa4f, santaTunnelMap + 59, 25, 0
.word 0x99fc71, santaWorkshopMap + 315, 29, 0
.word 0x99fee3, squareWinterOvalMap + 76325, 29, 0
.word 0x99ffae, squareWinterOvalMap + 76466, 28, 0
.word 0x9a0468, santaVillageMap + 2852, 63, 0
.word 0x9a04ac, squareWinterOvalMap + 1944, 47, 0
.word 0x9f2906, squareWinterOvalMap + 1346, 84, 0
.word 0xa050fc, santaHouseMap + 492, 43, 0
.word 0xa0d2ac, santaTunnelMap + 352, 26, 0
.word 0xa24edc, santaVillageMap + 92296, 128, 0
.word 0xa334bd, squareWinterOvalMap + 61, 37, 0
.word 0xa34460, squareWinterOvalMap + 7520, 63, 0
.word 0xa481d7, santaVillageMap + 2275, 63, 0
.word 0xa66148, santaHouseMap + 576, 35, 0
.word 0xa989e0, santaWorkshopMap + 1148, 55, 0
.word 0xa98b64, santaVillageMap + 3072, 54, 0
.word 0xad4a0e, squareWinterOvalMap + 1430, 73, 0
.word 0xad4ac0, santaHouseMap + 616, 51, 0
.word 0xad4acc, santaVillageMap + 2476, 67, 0
.word 0xad4d28, santaVillageMap + 3016, 35, 0
.word 0xad4dae, santaVillageMap + 3126, 25, 0
.word 0xaf5158, santaWorkshopMap + 816, 87, 0
.word 0xaff180, santaTunnelMap + 84, 24, 0
.word 0xaff180, santaHouseMap + 84, 24, 0
.word 0xaff1c7, santaVillageMap + 365, 27, 0
.word 0xaff1ef, santaVillageMap + 431, 31, 0
.word 0xaff5d6, squareWinterOvalMap + 76260, 32, 0
.word 0xaff5fe, squareWinterOvalMap + 76292, 32, 0
.word 0xaff6be, santaTunnelMap + 486, 44, 0
.word 0xaff9d4, squareWinterOvalMap + 2180, 35, 0
.word 0xaffa3c, santaVillageMap + 3312, 67, 0
.word 0xaffb20, squareWinterOvalMap + 2784, 4736, 0
.word 0xb058c2, squareWinterOvalMap + 37778, 1025, 0
.word 0xb06a50, santaVillageMap + 53046, 25, 0
.word 0xb06f38, squareWinterOvalMap + 43520, 512, 0
.word 0xb07d70, squareWinterOvalMap + 45216, 2048, 0
.word 0xb08f88, squareWinterOvalMap + 49328, 512, 0
.word 0xb09190, squareWinterOvalMap + 49848, 512, 0
.word 0xb0b3b8, squareWinterOvalMap + 56536, 512, 0
.word 0xb0bb60, squareWinterOvalMap + 66096, 40, 0
.word 0xb0eaf0, santaWorkshopMap + 1064, 27, 0
.word 0xb2c338, squareWinterOvalMap + 75912, 44, 0
.word 0xb2c580, squareWinterOvalMap + 128, 1218, 0
.word 0xb2c94f, santaWorkshopMap + 385, 29, 0
.word 0xb2cb47, santaVillageMap + 2407, 40, 0
.word 0xb2ccc7, santaVillageMap + 2915, 52, 0
.word 0xb2e06f, squareWinterOvalMap + 7583, 9005, 0
.word 0xb30395, squareWinterOvalMap + 30901, 4168, 0
.word 0xb31850, squareWinterOvalMap + 38888, 512, 0
.word 0xb31a58, squareWinterOvalMap + 39408, 2048, 0
.word 0xb32260, squareWinterOvalMap + 41464, 2048, 0
.word 0xb32cf8, squareWinterOvalMap + 44176, 512, 0
.word 0xb32f00, squareWinterOvalMap + 44696, 512, 0
.word 0xb33910, squareWinterOvalMap + 47272, 2048, 0
.word 0xb34528, squareWinterOvalMap + 50368, 2048, 0
.word 0xb34d30, squareWinterOvalMap + 52424, 2048, 0
.word 0xb35f80, squareWinterOvalMap + 65352, 600, 0
.word 0xb36200, squareWinterOvalMap + 66136, 2048, 0
.word 0xb36a08, squareWinterOvalMap + 68192, 2048, 0
.word 0xb37210, squareWinterOvalMap + 70248, 512, 0
.word 0xb37418, squareWinterOvalMap + 70768, 512, 0
.word 0xb37620, squareWinterOvalMap + 71288, 512, 0
.word 0xb37828, squareWinterOvalMap + 71808, 2048, 0
.word 0xb38030, squareWinterOvalMap + 73864, 2048, 0
.word 0xb3885c, squareWinterOvalMap + 75956, 300, 0
.word 0xb38ad0, santaHouseMap + 348, 38, 0
.word 0xb41ea8, santaTunnelMap + 440, 46, 0
.word 0xb4e5f0, santaWorkshopMap + 724, 62, 0
.word 0xb4e5f7, santaHouseMap + 535, 27, 0
.word 0xb4e5ff, squareWinterOvalMap + 1503, 47, 0
.word 0xb54623, squareWinterOvalMap + 1575, 72, 0
.word 0xb60b0e, santaTunnelMap + 530, 41, 0
.word 0xb65000, santaVillageMap + 2356, 26, 0
.word 0xb88dd4, santaWorkshopMap + 564, 34, 0
.word 0xbbcdd3, santaWorkshopMap + 167, 31, 0
.word 0xbbce7f, santaWorkshopMap + 349, 25, 0
.word 0xbbd0bb, santaWorkshopMap + 1091, 40, 0
.word 0xbd215f, santaHouseMap + 667, 44, 0
.word 0xbd21a8, santaVillageMap + 2560, 31, 0
.word 0xbfa18f, santaWorkshopMap + 203, 27, 0
.word 0xc124e0, santaWorkshopMap + 656, 59, 0
.word 0xc60aa7, santaVillageMap + 195, 37, 0
.word 0xc69bb3, santaVillageMap + 73159, 39, 0
.word 0xc72f07, santaWorkshopMap + 457, 29, 0
.word 0xc86d89, santaHouseMap + 9109, 63, 0
.word 0xca4a99, santaPortraitsTexture + 3577, 27, 0
.word 0xca9602, santaTexture + 87242, 105, 0
.word 0xcc019e, snowballTexture + 12598, 24, 0
.word 0xcc4d4d, snowballTexture + 109, 30, 0
.word 0xcc4d4d, snowballTexture + 229, 30, 0
.word 0xcc4d4d, snowballTexture + 349, 30, 0
.word 0xcc525b, snowballTexture + 1963, 67, 0
.word 0xcc525b, snowballTexture + 2387, 67, 0
.word 0xcc525b, snowballTexture + 2811, 67, 0
.word 0xcc526c, snowballTexture + 1556, 50, 0
.word 0xcc694d, snowballTexture + 10765, 25, 0
.word 0xcc694d, snowballTexture + 12285, 25, 0
.word 0xd328f4, santaTunnelMap + 31653, 24, 0
.word 0xd329be, snowballTexture + 4358, 76, 0
.word 0xd329be, snowballTexture + 5038, 76, 0
.word 0xd329be, snowballTexture + 5718, 76, 0
.word 0xd329be, snowballTexture + 6398, 76, 0
.word 0xd329be, snowballTexture + 7078, 76, 0
.word 0xd329be, snowballTexture + 7758, 76, 0
.word 0xd329be, snowballTexture + 8438, 76, 0
.word 0xd329be, snowballTexture + 9118, 76, 0
.word 0xd49b95, snowballTexture + 469, 37, 0
.word 0xd49b99, snowballTexture + 833, 33, 0
.word 0xd49b9c, snowballTexture + 1196, 30, 0
.word 0xd7dc20, santaVillageMap + 2716, 30, 0
.word 0, 0, 0, 0
.globl modOwnParts
modOwnParts:
.word santaTextureOwn + 0, santaTexture + 0, 5070
.word santaTextureOwn + 5070, santaTexture + 5128, 1745
.word santaTextureOwn + 6815, santaTexture + 6928, 2120
.word santaTextureOwn + 8935, santaTexture + 9096, 6987
.word santaTextureOwn + 15922, santaTexture + 16128, 24630
.word santaTextureOwn + 40552, santaTexture + 40816, 32910
.word santaTextureOwn + 73462, santaTexture + 73856, 13386
.word santaTextureOwn + 86848, santaTexture + 87347, 7826
.word santaTextureOwn + 94674, santaTexture + 95275, 9909
.word santaTextureOwn + 104583, santaTexture + 105232, 11960
.word santaTextureOwn + 116543, santaTexture + 117240, 2374
.word santaTextureOwn + 118917, santaTexture + 119744, 5838
.word santaTextureOwn + 124755, santaTexture + 125640, 12204
.word santaTextureOwn + 136959, santaTexture + 137912, 5966
.word santaTextureOwn + 142925, santaTexture + 143936, 1752
.word santaTextureOwn + 144677, santaTexture + 145736, 1742
.word santaTextureOwn + 146419, santaTexture + 147536, 1712
.word santaTextureOwn + 148131, santaTexture + 149336, 7230
.word santaTextureOwn + 155361, santaTexture + 156624, 4000
.word santaTextureOwn + 159361, santaTexture + 160672, 23520
.word santaTextureOwn + 182881, santaTexture + 184240, 16950
.word santaTextureOwn + 199831, santaTexture + 201248, 1745
.word santaTextureOwn + 201576, santaTexture + 203048, 16294
.word santaTextureOwn + 217870, santaTexture + 219400, 5854
.word santaTextureOwn + 223724, santaTexture + 225312, 6238
.word santaTextureOwn + 229962, santaTexture + 231608, 6300
.word santaTextureOwn + 236262, santaTexture + 237963, 131
.word santaTextureOwn + 236393, santaTexture + 238132, 3
.word santaTextureOwn + 236396, santaTexture + 238174, 489
.word santaTextureOwn + 236885, santaTexture + 238688, 2167
.word santaTextureOwn + 239052, santaTexture + 240965, 3
.word snowballTextureOwn + 0, snowballTexture + 0, 109
.word snowballTextureOwn + 109, snowballTexture + 139, 90
.word snowballTextureOwn + 199, snowballTexture + 259, 90
.word snowballTextureOwn + 289, snowballTexture + 379, 90
.word snowballTextureOwn + 379, snowballTexture + 506, 327
.word snowballTextureOwn + 706, snowballTexture + 866, 330
.word snowballTextureOwn + 1036, snowballTexture + 1226, 330
.word snowballTextureOwn + 1366, snowballTexture + 1606, 357
.word snowballTextureOwn + 1723, snowballTexture + 2030, 357
.word snowballTextureOwn + 2080, snowballTexture + 2454, 357
.word snowballTextureOwn + 2437, snowballTexture + 2878, 1480
.word snowballTextureOwn + 3917, snowballTexture + 4434, 604
.word snowballTextureOwn + 4521, snowballTexture + 5114, 604
.word snowballTextureOwn + 5125, snowballTexture + 5794, 604
.word snowballTextureOwn + 5729, snowballTexture + 6474, 604
.word snowballTextureOwn + 6333, snowballTexture + 7154, 604
.word snowballTextureOwn + 6937, snowballTexture + 7834, 604
.word snowballTextureOwn + 7541, snowballTexture + 8514, 604
.word snowballTextureOwn + 8145, snowballTexture + 9194, 1571
.word snowballTextureOwn + 9716, snowballTexture + 10790, 1495
.word snowballTextureOwn + 11211, snowballTexture + 12310, 288
.word snowballTextureOwn + 11499, snowballTexture + 12622, 58
.word snowballTextureOwn + 11557, snowballTexture + 12706, 26
.word snowballTextureOwn + 11583, snowballTexture + 12758, 310
.word snowballTextureOwn + 11893, snowballTexture + 13100, 41
.word snowballTextureOwn + 11934, snowballTexture + 13188, 360
.word santaTunnelMapOwn + 0, santaTunnelMap + 0, 59
.word santaTunnelMapOwn + 59, santaTunnelMap + 108, 244
.word santaTunnelMapOwn + 303, santaTunnelMap + 378, 14
.word santaTunnelMapOwn + 317, santaTunnelMap + 435, 5
.word santaTunnelMapOwn + 322, santaTunnelMap + 571, 77
.word santaTunnelMapOwn + 399, santaTunnelMap + 676, 1396
.word santaTunnelMapOwn + 1795, santaTunnelMap + 2096, 4167
.word santaTunnelMapOwn + 5962, santaTunnelMap + 6396, 25257
.word santaTunnelMapOwn + 31219, santaTunnelMap + 31677, 4319
.word santaVillageMapOwn + 0, santaVillageMap + 0, 195
.word santaVillageMapOwn + 195, santaVillageMap + 232, 133
.word santaVillageMapOwn + 328, santaVillageMap + 392, 39
.word santaVillageMapOwn + 367, santaVillageMap + 462, 33
.word santaVillageMapOwn + 400, santaVillageMap + 526, 1722
.word santaVillageMapOwn + 2122, santaVillageMap + 2338, 18
.word santaVillageMapOwn + 2140, santaVillageMap + 2447, 29
.word santaVillageMapOwn + 2169, santaVillageMap + 2543, 17
.word santaVillageMapOwn + 2186, santaVillageMap + 2591, 9
.word santaVillageMapOwn + 2195, santaVillageMap + 2638, 14
.word santaVillageMapOwn + 2209, santaVillageMap + 2695, 21
.word santaVillageMapOwn + 2230, santaVillageMap + 2746, 106
.word santaVillageMapOwn + 2336, santaVillageMap + 2967, 49
.word santaVillageMapOwn + 2385, santaVillageMap + 3051, 21
.word santaVillageMapOwn + 2406, santaVillageMap + 3151, 69
.word santaVillageMapOwn + 2475, santaVillageMap + 3263, 49
.word santaVillageMapOwn + 2524, santaVillageMap + 3379, 6211
.word santaVillageMapOwn + 8735, santaVillageMap + 9616, 925
.word santaVillageMapOwn + 9660, santaVillageMap + 10568, 18787
.word santaVillageMapOwn + 28447, santaVillageMap + 29552, 23494
.word santaVillageMapOwn + 51941, santaVillageMap + 53071, 6948
.word santaVillageMapOwn + 58889, santaVillageMap + 60044, 1511
.word santaVillageMapOwn + 60400, santaVillageMap + 61580, 11579
.word santaVillageMapOwn + 71979, santaVillageMap + 73198, 14
.word santaVillageMapOwn + 71993, santaVillageMap + 73724, 8
.word santaVillageMapOwn + 72001, santaVillageMap + 74756, 8
.word santaVillageMapOwn + 72009, santaVillageMap + 75276, 17020
.word santaVillageMapOwn + 89029, santaVillageMap + 92424, 352
.word santaWorkshopMapOwn + 0, santaWorkshopMap + 0, 59
.word santaWorkshopMapOwn + 59, santaWorkshopMap + 84, 47
.word santaWorkshopMapOwn + 106, santaWorkshopMap + 161, 6
.word santaWorkshopMapOwn + 112, santaWorkshopMap + 198, 5
.word santaWorkshopMapOwn + 117, santaWorkshopMap + 230, 9
.word santaWorkshopMapOwn + 126, santaWorkshopMap + 264, 11
.word santaWorkshopMapOwn + 137, santaWorkshopMap + 300, 15
.word santaWorkshopMapOwn + 152, santaWorkshopMap + 344, 5
.word santaWorkshopMapOwn + 157, santaWorkshopMap + 374, 11
.word santaWorkshopMapOwn + 168, santaWorkshopMap + 414, 7
.word santaWorkshopMapOwn + 175, santaWorkshopMap + 446, 11
.word santaWorkshopMapOwn + 186, santaWorkshopMap + 486, 78
.word santaWorkshopMapOwn + 264, santaWorkshopMap + 598, 58
.word santaWorkshopMapOwn + 322, santaWorkshopMap + 715, 9
.word santaWorkshopMapOwn + 331, santaWorkshopMap + 786, 30
.word santaWorkshopMapOwn + 361, santaWorkshopMap + 942, 6
.word santaWorkshopMapOwn + 367, santaWorkshopMap + 1035, 29
.word santaWorkshopMapOwn + 396, santaWorkshopMap + 1131, 17
.word santaWorkshopMapOwn + 413, santaWorkshopMap + 1203, 5
.word santaWorkshopMapOwn + 418, santaWorkshopMap + 1258, 15332
.word santaWorkshopMapOwn + 15750, santaWorkshopMap + 16631, 29285
.word santaWorkshopMapOwn + 45035, santaWorkshopMap + 45962, 1650
.word santaWorkshopMapOwn + 46685, santaWorkshopMap + 47658, 90
.word santaWorkshopMapOwn + 46775, santaWorkshopMap + 47794, 90
.word santaWorkshopMapOwn + 46865, santaWorkshopMap + 47930, 426
.word santaHouseMapOwn + 0, santaHouseMap + 0, 59
.word santaHouseMapOwn + 59, santaHouseMap + 108, 240
.word santaHouseMapOwn + 299, santaHouseMap + 386, 62
.word santaHouseMapOwn + 361, santaHouseMap + 491, 1
.word santaHouseMapOwn + 362, santaHouseMap + 562, 14
.word santaHouseMapOwn + 376, santaHouseMap + 611, 5
.word santaHouseMapOwn + 381, santaHouseMap + 743, 8366
.word santaHouseMapOwn + 8747, santaHouseMap + 9172, 10270
.word santaHouseMapOwn + 19017, santaHouseMap + 19469, 1765
.word santaHouseMapOwn + 20782, santaHouseMap + 21508, 8200
.word santaHouseMapOwn + 28982, santaHouseMap + 29732, 10732
.word santaHouseMapOwn + 39714, santaHouseMap + 40510, 90
.word santaHouseMapOwn + 39804, santaHouseMap + 40646, 302
.word squareWinterOvalMapOwn + 0, squareWinterOvalMap + 0, 61
.word squareWinterOvalMapOwn + 61, squareWinterOvalMap + 1647, 97
.word squareWinterOvalMapOwn + 158, squareWinterOvalMap + 1779, 165
.word squareWinterOvalMapOwn + 323, squareWinterOvalMap + 1991, 189
.word squareWinterOvalMapOwn + 512, squareWinterOvalMap + 2215, 249
.word squareWinterOvalMapOwn + 761, squareWinterOvalMap + 2495, 289
.word squareWinterOvalMapOwn + 1050, squareWinterOvalMap + 16588, 14313
.word squareWinterOvalMapOwn + 15363, squareWinterOvalMap + 35069, 2622
.word squareWinterOvalMapOwn + 17985, squareWinterOvalMap + 38803, 85
.word squareWinterOvalMapOwn + 18070, squareWinterOvalMap + 39400, 8
.word squareWinterOvalMapOwn + 18078, squareWinterOvalMap + 41456, 8
.word squareWinterOvalMapOwn + 18086, squareWinterOvalMap + 43512, 8
.word squareWinterOvalMapOwn + 18094, squareWinterOvalMap + 44032, 8
.word squareWinterOvalMapOwn + 18102, squareWinterOvalMap + 44168, 8
.word squareWinterOvalMapOwn + 18110, squareWinterOvalMap + 44688, 8
.word squareWinterOvalMapOwn + 18118, squareWinterOvalMap + 45208, 8
.word squareWinterOvalMapOwn + 18126, squareWinterOvalMap + 47264, 8
.word squareWinterOvalMapOwn + 18134, squareWinterOvalMap + 49320, 8
.word squareWinterOvalMapOwn + 18142, squareWinterOvalMap + 49840, 8
.word squareWinterOvalMapOwn + 18150, squareWinterOvalMap + 50360, 8
.word squareWinterOvalMapOwn + 18158, squareWinterOvalMap + 52416, 8
.word squareWinterOvalMapOwn + 18166, squareWinterOvalMap + 54472, 8
.word squareWinterOvalMapOwn + 18174, squareWinterOvalMap + 56528, 8
.word squareWinterOvalMapOwn + 18182, squareWinterOvalMap + 57048, 8224
.word squareWinterOvalMapOwn + 26406, squareWinterOvalMap + 65339, 13
.word squareWinterOvalMapOwn + 26419, squareWinterOvalMap + 65952, 144
.word squareWinterOvalMapOwn + 26563, squareWinterOvalMap + 68184, 8
.word squareWinterOvalMapOwn + 26571, squareWinterOvalMap + 70240, 8
.word squareWinterOvalMapOwn + 26579, squareWinterOvalMap + 70760, 8
.word squareWinterOvalMapOwn + 26587, squareWinterOvalMap + 71280, 8
.word squareWinterOvalMapOwn + 26595, squareWinterOvalMap + 71800, 8
.word squareWinterOvalMapOwn + 26603, squareWinterOvalMap + 73856, 8
.word squareWinterOvalMapOwn + 26611, squareWinterOvalMap + 76256, 4
.word squareWinterOvalMapOwn + 26615, squareWinterOvalMap + 76324, 1
.word squareWinterOvalMapOwn + 26616, squareWinterOvalMap + 76354, 11
.word squareWinterOvalMapOwn + 26627, squareWinterOvalMap + 76390, 44
.word squareWinterOvalMapOwn + 26671, squareWinterOvalMap + 76462, 4
.word squareWinterOvalMapOwn + 26675, squareWinterOvalMap + 76494, 194
.word santaPortraitsTextureOwn + 0, santaPortraitsTexture + 0, 3524
.word santaPortraitsTextureOwn + 3524, santaPortraitsTexture + 3562, 15
.word santaPortraitsTextureOwn + 3539, santaPortraitsTexture + 3604, 12
.word 0, 0, 0
.globl modGameTexts
modGameTexts:
.2byte 11, 56
.word christmasGame11_56, 64
.2byte 11, 94
.word christmasGame11_94, 72
.2byte 63, 157
.word christmasGame63_157, 116
.2byte 63, 373
.word christmasGame63_373, 96
.2byte 63, 380
.word christmasGame63_380, 52
.2byte 13, 76
.word christmasGame13_76, 80
.2byte 6, 206
.word christmasGame6_206, 136
.2byte 21, 75
.word christmasGame21_75, 80
.2byte 33, 26
.word christmasGame33_26, 76
.2byte 39, 24
.word christmasGame39_24, 108
.2byte 8, 45
.word christmasGame8_45, 192
.2byte 8, 54
.word christmasGame8_54, 60
.2byte 8, 55
.word christmasGame8_55, 112
.word 0, 0, 0
.globl modNumbers
modNumbers:
.word christmasNumber0, CHRISTMAS_TEXT_INDEX
.word christmasNumber1, CHRISTMAS_TEXT_INDEX
.word christmasNumber2, CHRISTMAS_TEXT_INDEX
.word christmasNumber3, CHRISTMAS_TEXT_INDEX
.word christmasNumber4, CHRISTMAS_TEXT_INDEX
.word christmasNumber5, CHRISTMAS_TEXT_INDEX
.word christmasNumber6, CHRISTMAS_TEXT_INDEX
.word christmasNumber7, CHRISTMAS_TEXT_INDEX
.word christmasNumber8, CHRISTMAS_TEXT_INDEX
.word christmasNumber9, CHRISTMAS_TEXT_INDEX
.word christmasNumber10, CHRISTMAS_TEXT_INDEX
.word christmasNumber11, CHRISTMAS_TEXT_INDEX
.word christmasNumber12, CHRISTMAS_TEXT_INDEX
.word christmasNumber13, CHRISTMAS_TEXT_INDEX
.word christmasNumber14, CHRISTMAS_TEXT_INDEX
.word christmasNumber15, CHRISTMAS_TEXT_INDEX
.word christmasNumber16, CHRISTMAS_TEXT_INDEX
.word christmasNumber17, ENTITY_ASSET_SANTA
.word christmasNumber18, CHRISTMAS_TEXT_INDEX
.word christmasNumber19, CHRISTMAS_TEXT_INDEX
.word christmasNumber20, CHRISTMAS_TEXT_INDEX
.word christmasNumber21, CHRISTMAS_TEXT_INDEX
.word christmasNumber22, CHRISTMAS_TEXT_INDEX
.word christmasNumber23, CHRISTMAS_TEXT_INDEX
.word christmasNumber24, CHRISTMAS_TEXT_INDEX
.word christmasNumber25, CHRISTMAS_TEXT_INDEX
.word christmasNumber26, CHRISTMAS_TEXT_INDEX
.word christmasNumber27, CHRISTMAS_TEXT_INDEX
.word christmasNumber28, CHRISTMAS_TEXT_INDEX
.word christmasNumber29, CHRISTMAS_TEXT_INDEX
.word christmasNumber30, CHRISTMAS_TEXT_INDEX
.word christmasNumber31, CHRISTMAS_TEXT_INDEX
.word christmasNumber32, CHRISTMAS_TEXT_INDEX
.word christmasNumber33, CHRISTMAS_TEXT_INDEX
.word christmasNumber34, CHRISTMAS_TEXT_INDEX
.word christmasNumber35, CHRISTMAS_TEXT_INDEX
.word christmasNumber36, CHRISTMAS_TEXT_INDEX
.word christmasNumber37, CHRISTMAS_TEXT_INDEX
.word christmasNumber38, CHRISTMAS_TEXT_INDEX
.word christmasNumber39, CHRISTMAS_TEXT_INDEX
.word christmasNumber40, ENTITY_ASSET_SANTA
.word christmasNumber41, CHRISTMAS_TEXT_INDEX
.word christmasNumber42, CHRISTMAS_TEXT_INDEX
.word christmasNumber43, CHRISTMAS_TEXT_INDEX
.word christmasNumber44, ENTITY_ASSET_SANTA
.word christmasNumber45, CHRISTMAS_TEXT_INDEX
.word christmasNumber46, CHRISTMAS_TEXT_INDEX
.word christmasNumber47, CHRISTMAS_TEXT_INDEX
.word christmasNumber48, CHRISTMAS_TEXT_INDEX
.word christmasNumber49, CHRISTMAS_TEXT_INDEX
.word christmasNumber50, CHRISTMAS_TEXT_INDEX
.word christmasNumber51, CHRISTMAS_TEXT_INDEX
.word christmasNumber52, CHRISTMAS_TEXT_INDEX
.word christmasNumber53, CHRISTMAS_TEXT_INDEX
.word christmasNumber54, CHRISTMAS_TEXT_INDEX
.word christmasNumber55, CHRISTMAS_TEXT_INDEX
.word christmasNumber56, CHRISTMAS_TEXT_INDEX
.word christmasNumber57, CHRISTMAS_TEXT_INDEX
.word christmasNumber58, CHRISTMAS_TEXT_INDEX
.word snowballFightNumber0, DIALOGUE_SNOWBALL
.word snowballFightNumber1, SNOWBALL_TEXT_INDEX
.word snowballFightNumber2, SNOWBALL_TEXT_INDEX
.word snowballFightNumber3, DIALOGUE_SNOWBALL
.word snowballFightNumber4, SNOWBALL_TEXT_INDEX
.word snowballFightNumber5, SNOWBALL_TEXT_INDEX
.word snowballFightNumber6, SNOWBALL_TEXT_INDEX
.word snowballFightNumber7, SNOWBALL_TEXT_INDEX
.word snowballFightNumber8, SNOWBALL_TEXT_INDEX
.word snowballFightNumber9, SNOWBALL_TEXT_INDEX
.word snowballFightNumber10, SNOWBALL_TEXT_INDEX
.word snowballFightNumber11, SNOWBALL_TEXT_INDEX
.word snowballFightNumber12, SNOWBALL_TEXT_INDEX
.word snowballFightNumber13, SNOWBALL_TEXT_INDEX
.word snowballFightNumber14, SNOWBALL_TEXT_INDEX
.word snowballFightNumber15, SNOWBALL_TEXT_INDEX
.word snowballFightNumber16, SNOWBALL_TEXT_INDEX
.word snowballFightNumber17, SNOWBALL_TEXT_INDEX
.word snowballFightNumber18, SNOWBALL_TEXT_INDEX
.word snowballFightNumber19, SNOWBALL_TEXT_INDEX
.word snowballFightNumber20, SNOWBALL_TEXT_INDEX
.word snowballFightNumber21, SNOWBALL_TEXT_INDEX
.word 0, 0
.globl modPortraits
modPortraits:
.word _santaPortraitsTextureSegmentRomStart, _santaPortraitsTextureSegmentRomEnd, _santaPortraitsAssetsIndexSegmentRomStart, _santaPortraitsAssetsIndexSegmentRomEnd, _santaPortraitsSpritesheetIndexSegmentRomStart, _santaPortraitsSpritesheetIndexSegmentRomEnd
.2byte 143, 3
.space 28
.section .bss, "aw", @nobits
.balign 16
santaTexture: .space 240968
santaTextureEnd:
.balign 16
snowballTexture: .space 13596
snowballTextureEnd:
.balign 16
santaTunnelMap: .space 35996
santaTunnelMapEnd:
.balign 16
santaVillageMap: .space 92776
santaVillageMapEnd:
.balign 16
santaWorkshopMap: .space 48356
santaWorkshopMapEnd:
.balign 16
santaHouseMap: .space 40948
santaHouseMapEnd:
.balign 16
squareWinterOvalMap: .space 76688
squareWinterOvalMapEnd:
.balign 16
santaPortraitsTexture: .space 3616
santaPortraitsTextureEnd:
