	.include "asm/macros.inc"

@ Pokemon Red/Blue music "JigglypuffSong" (audio bank 3), converted from pret audio/music/jigglypuffsong.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_JigglypuffSong_Ch1_gbs:
	gbs_switch 0
gbs_rb_JigglypuffSong_Ch1:
	tempo 144
	volume 7, 7
	vibrato 8, 2, 4
	duty_cycle 2
	duty_cycle_pattern 2, 2, 1, 1
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 13, 6, 7
	octave 4
	note E_, 8
	note_type 12, 6, 7
	note B_, 2
	note Gs, 6
	note Fs, 8
	note Gs, 2
	note A_, 6
	note Gs, 8
	note Fs, 4
	note Gs, 4
	note E_, 10
	sound_ret

gbs_rb_JigglypuffSong_Ch2_gbs:
	gbs_switch 1
gbs_rb_JigglypuffSong_Ch2:
	vibrato 5, 1, 5
	duty_cycle 2
	duty_cycle_pattern 0, 0, 2, 2
	note_type 12, 10, 7
	octave 4
	note E_, 8
	note B_, 2
	note Gs, 6
	note Fs, 8
	note Gs, 2
	note A_, 6
	note Gs, 8
	note Fs, 4
	note Gs, 4
	note E_, 10
	sound_ret

	.align 4
	.global gbs_rb_jigglypuffsong_Header
gbs_rb_jigglypuffsong_Header:
	.byte 2	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_JigglypuffSong_Ch1_gbs
	.int gbs_rb_JigglypuffSong_Ch2_gbs
