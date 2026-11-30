	.include "asm/macros.inc"

@ Pokemon Red/Blue music "Lavender" (audio bank 1), converted from pret audio/music/lavender.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_Lavender_Ch1_gbs:
	gbs_switch 0
gbs_rb_Lavender_Ch1:
	tempo 152
	volume 7, 7
	duty_cycle 1
	pitch_offset 1	@ toggle_perfect_pitch
	vibrato 0, 8, 8
	note_type 12, 8, 7
	rest 16
	rest 16
	rest 16
	rest 16
	note_type 12, 10, 7
gbs_rb_Lavender_Ch1.mainloop:
	octave 3
	note G_, 8
	note G_, 8
	note E_, 8
	note E_, 8
	note G_, 4
	note Fs, 4
	note E_, 4
	note B_, 4
	note Cs, 8
	note Cs, 8
	note G_, 8
	note G_, 8
	note Fs, 8
	note Fs, 8
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 4
	note C_, 8
	note C_, 8
	octave 3
	note G_, 8
	note G_, 8
	note E_, 8
	note E_, 8
	note G_, 4
	note Fs, 4
	note E_, 4
	note B_, 4
	note Cs, 8
	note Cs, 8
	note G_, 8
	note G_, 8
	note Fs, 8
	note Fs, 8
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	note C_, 8
	note C_, 8
	rest 16
	rest 16
	rest 16
	rest 16
	sound_loop 0, gbs_rb_Lavender_Ch1.mainloop

gbs_rb_Lavender_Ch2_gbs:
	gbs_switch 1
gbs_rb_Lavender_Ch2:
	vibrato 0, 3, 4
	duty_cycle 3
	note_type 12, 9, 1
gbs_rb_Lavender_Ch2.mainloop:
	octave 5
	note C_, 4
	note G_, 4
	note B_, 4
	note Fs, 4
	sound_loop 0, gbs_rb_Lavender_Ch2.mainloop

gbs_rb_Lavender_Ch3_gbs:
	gbs_switch 2
gbs_rb_Lavender_Ch3:
	vibrato 4, 1, 1
	note_type 12, 3, 10
	rest 16
	rest 16
	rest 16
	rest 16
	note_type 12, 2, 10
gbs_rb_Lavender_Ch3.mainloop:
	octave 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note_type 12, 3, 10
	octave 6
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	note_type 12, 2, 10
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 7
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 4
	note E_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note E_, 16
	note D_, 16
	note C_, 16
	note E_, 4
	note C_, 4
	octave 3
	note B_, 4
	octave 4
	note E_, 4
	note_type 12, 2, 10
	octave 6
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 7
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 8
	note B_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	octave 4
	note E_, 4
	note G_, 4
	note Fs, 4
	note B_, 4
	sound_loop 0, gbs_rb_Lavender_Ch3.mainloop

gbs_rb_Lavender_Ch4_gbs:
	gbs_switch 3
	toggle_noise 0	@ Crystal drum kit 0 = Gen 1 instruments [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12]
gbs_rb_Lavender_Ch4:
	drum_speed 12
	rest 16
	rest 16
	rest 16
	rest 16
gbs_rb_Lavender_Ch4.mainloop:
	note 7, 8	@ Gen 1 drum 7
	note 7, 8	@ Gen 1 drum 7
	sound_loop 0, gbs_rb_Lavender_Ch4.mainloop

	.align 4
	.global gbs_rb_lavender_Header
gbs_rb_lavender_Header:
	.byte 4	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_Lavender_Ch1_gbs
	.int gbs_rb_Lavender_Ch2_gbs
	.int gbs_rb_Lavender_Ch3_gbs
	.int gbs_rb_Lavender_Ch4_gbs
