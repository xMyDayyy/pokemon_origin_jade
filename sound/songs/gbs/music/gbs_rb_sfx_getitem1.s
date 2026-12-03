	.include "asm/macros.inc"

@ Pokemon Red/Blue sound effect "Get_Item1_1" (audio bank 1), converted from pret audio/sfx/get_item1_1.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_sfx_Get_Item1_1_Ch5_gbs:
	gbs_switch 0
	tempo 256	@ Gen 1 SFX tempo
	volume 7, 7
gbs_rb_sfx_Get_Item1_1_Ch5:
	@ execute_music (no effect on music channels)
	@ tempo 256 (Gen 1 SFX channels always run at tempo 256)
	@ volume 7, 7 (set at the start)
	vibrato 6, 2, 6
	duty_cycle 2
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 4, 11, 1
	octave 3
	note Gs, 2
	note Gs, 2
	note Gs, 2
	note_type 12, 11, 3
	octave 4
	note E_, 4
	sound_ret

gbs_rb_sfx_Get_Item1_1_Ch6_gbs:
	gbs_switch 1
gbs_rb_sfx_Get_Item1_1_Ch6:
	@ execute_music (no effect on music channels)
	vibrato 8, 2, 7
	duty_cycle 2
	note_type 4, 12, 1
	octave 4
	note E_, 2
	note E_, 2
	note E_, 2
	note_type 12, 12, 3
	note B_, 4
	sound_ret

gbs_rb_sfx_Get_Item1_1_Ch7_gbs:
	gbs_switch 2
gbs_rb_sfx_Get_Item1_1_Ch7:
	@ execute_music (no effect on music channels)
	note_type 4, 1, 0
	octave 4
	note B_, 1
	rest 1
	note B_, 1
	rest 1
	note B_, 1
	rest 1
	note_type 12, 1, 0
	octave 4
	note B_, 2
	rest 2
	sound_ret

	.align 4
	.global gbs_rb_sfx_getitem1_Header
gbs_rb_sfx_getitem1_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_sfx_Get_Item1_1_Ch5_gbs
	.int gbs_rb_sfx_Get_Item1_1_Ch6_gbs
	.int gbs_rb_sfx_Get_Item1_1_Ch7_gbs
