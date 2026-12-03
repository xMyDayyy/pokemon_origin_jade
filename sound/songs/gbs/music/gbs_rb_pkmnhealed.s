	.include "asm/macros.inc"

@ Pokemon Red/Blue music "PkmnHealed" (audio bank 1), converted from pret audio/music/pkmnhealed.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_PkmnHealed_Ch1_gbs:
	gbs_switch 0
gbs_rb_PkmnHealed_Ch1:
	tempo 144
	volume 7, 7
	duty_cycle 2
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 12, 8, 1
	rest 2
	.byte _pitch_slide, 0, ((8 - 4) << 4) | B_	@ pitch_slide 1, 4, B_
	note B_, 2
	.byte _pitch_slide, 0, ((8 - 3) << 4) | E_	@ pitch_slide 1, 3, E_
	note B_, 2
	.byte _pitch_slide, 0, ((8 - 4) << 4) | E_	@ pitch_slide 1, 4, E_
	note E_, 2
	rest 4
	.byte _pitch_slide, 0, ((8 - 5) << 4) | B_	@ pitch_slide 1, 5, B_
	note E_, 4
	.byte _pitch_slide, 0, ((8 - 4) << 4) | B_	@ pitch_slide 1, 4, B_
	note B_, 4
	sound_ret

gbs_rb_PkmnHealed_Ch2_gbs:
	gbs_switch 1
gbs_rb_PkmnHealed_Ch2:
	duty_cycle 2
	note_type 12, 12, 3
	octave 4
	note B_, 4
	note B_, 4
	note B_, 2
	note Gs, 2
	note_type 12, 12, 4
	octave 5
	note E_, 8
	sound_ret

gbs_rb_PkmnHealed_Ch3_gbs:
	gbs_switch 2
gbs_rb_PkmnHealed_Ch3:
	note_type 12, 1, 0
	octave 4
	note E_, 2
	rest 2
	note E_, 2
	rest 2
	note E_, 2
	note Gs, 2
	note E_, 6
	rest 2
	sound_ret

	.align 4
	.global gbs_rb_pkmnhealed_Header
gbs_rb_pkmnhealed_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_PkmnHealed_Ch1_gbs
	.int gbs_rb_PkmnHealed_Ch2_gbs
	.int gbs_rb_PkmnHealed_Ch3_gbs
