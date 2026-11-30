	.include "asm/macros.inc"

@ Pokemon Red/Blue sound effect "Get_Key_Item_1" (audio bank 1), converted from pret audio/sfx/get_key_item_1.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_sfx_Get_Key_Item_1_Ch5_gbs:
	gbs_switch 0
	tempo 256	@ Gen 1 SFX tempo
	volume 7, 7
gbs_rb_sfx_Get_Key_Item_1_Ch5:
	@ execute_music (no effect on music channels)
	@ tempo 256 (Gen 1 SFX channels always run at tempo 256)
	@ volume 7, 7 (set at the start)
	duty_cycle 2
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 5, 10, 4
	octave 3
	note As, 4
	note_type 5, 11, 1
	octave 4
	note C_, 2
	note C_, 1
	note C_, 1
	note_type 5, 10, 4
	note Ds, 4
	note_type 5, 11, 1
	note F_, 2
	note F_, 1
	note F_, 1
	note_type 5, 11, 4
	note As, 8
	sound_ret

gbs_rb_sfx_Get_Key_Item_1_Ch6_gbs:
	gbs_switch 1
gbs_rb_sfx_Get_Key_Item_1_Ch6:
	@ execute_music (no effect on music channels)
	vibrato 4, 2, 3
	duty_cycle 2
	note_type 5, 13, 1
	octave 4
	note G_, 2
	note G_, 1
	note G_, 1
	note_type 5, 12, 4
	note Ds, 4
	note_type 5, 13, 1
	note Gs, 2
	note Gs, 1
	note Gs, 1
	note As, 2
	note As, 1
	note As, 1
	note_type 5, 12, 4
	octave 5
	note Ds, 8
	sound_ret

gbs_rb_sfx_Get_Key_Item_1_Ch7_gbs:
	gbs_switch 2
gbs_rb_sfx_Get_Key_Item_1_Ch7:
	@ execute_music (no effect on music channels)
	note_type 5, 1, 0
	octave 4
	note Ds, 4
	note Gs, 4
	note G_, 4
	note F_, 4
	note Ds, 8
	sound_ret

	.align 4
	.global gbs_rb_sfx_getkeyitem_Header
gbs_rb_sfx_getkeyitem_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_sfx_Get_Key_Item_1_Ch5_gbs
	.int gbs_rb_sfx_Get_Key_Item_1_Ch6_gbs
	.int gbs_rb_sfx_Get_Key_Item_1_Ch7_gbs
