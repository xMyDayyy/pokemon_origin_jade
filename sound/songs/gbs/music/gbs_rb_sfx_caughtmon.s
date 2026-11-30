	.include "asm/macros.inc"

@ Pokemon Red/Blue sound effect "Caught_Mon" (audio bank 2), converted from pret audio/sfx/caught_mon.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_sfx_Caught_Mon_Ch5_gbs:
	gbs_switch 0
	tempo 256	@ Gen 1 SFX tempo
	volume 7, 7
gbs_rb_sfx_Caught_Mon_Ch5:
	@ execute_music (no effect on music channels)
	@ tempo 256 (Gen 1 SFX channels always run at tempo 256)
	@ volume 7, 7 (set at the start)
	duty_cycle 3
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 6, 11, 2
	octave 3
	note E_, 2
	note Fs, 2
	note Gs, 2
	note Gs, 1
	note Gs, 1
	note B_, 2
	octave 4
	note Cs, 2
	note Ds, 2
	note Ds, 1
	note Ds, 1
	note_type 6, 11, 5
	note E_, 8
	sound_ret

gbs_rb_sfx_Caught_Mon_Ch6_gbs:
	gbs_switch 1
gbs_rb_sfx_Caught_Mon_Ch6:
	@ execute_music (no effect on music channels)
	duty_cycle 2
	note_type 6, 12, 2
	octave 4
	note Gs, 2
	note Gs, 1
	note Gs, 1
	note E_, 2
	note E_, 1
	note E_, 1
	note B_, 2
	note B_, 1
	note B_, 1
	note A_, 2
	note A_, 1
	note A_, 1
	note_type 6, 12, 5
	note Gs, 8
	sound_ret

gbs_rb_sfx_Caught_Mon_Ch7_gbs:
	gbs_switch 2
gbs_rb_sfx_Caught_Mon_Ch7:
	@ execute_music (no effect on music channels)
	note_type 6, 1, 0
	octave 4
	note B_, 2
	rest 2
	octave 5
	note Cs, 2
	rest 2
	note Ds, 2
	rest 2
	note Fs, 2
	note G_, 2
	note Gs, 4
	sound_ret

	.align 4
	.global gbs_rb_sfx_caughtmon_Header
gbs_rb_sfx_caughtmon_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_sfx_Caught_Mon_Ch5_gbs
	.int gbs_rb_sfx_Caught_Mon_Ch6_gbs
	.int gbs_rb_sfx_Caught_Mon_Ch7_gbs
