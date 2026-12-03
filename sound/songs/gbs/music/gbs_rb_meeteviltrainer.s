	.include "asm/macros.inc"

@ Pokemon Red/Blue music "MeetEvilTrainer" (audio bank 3), converted from pret audio/music/meeteviltrainer.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_MeetEvilTrainer_Ch1_gbs:
	gbs_switch 0
gbs_rb_MeetEvilTrainer_Ch1:
	tempo 124
	volume 7, 7
	duty_cycle 2
	pitch_offset 1	@ toggle_perfect_pitch
	note_type 12, 11, 1
	rest 4
	octave 3
	note D_, 2
	note Cs, 2
	note_type 12, 4, -7
	note D_, 4
gbs_rb_MeetEvilTrainer_Ch1.mainloop:
	note_type 12, 10, 1
	note D_, 4
	note D_, 4
	note D_, 4
	note_type 12, 7, 0
	note D_, 4
	sound_loop 0, gbs_rb_MeetEvilTrainer_Ch1.mainloop

gbs_rb_MeetEvilTrainer_Ch2_gbs:
	gbs_switch 1
gbs_rb_MeetEvilTrainer_Ch2:
	duty_cycle 1
	note_type 12, 11, 6
	octave 3
	note B_, 2
	note As, 2
	note B_, 8
gbs_rb_MeetEvilTrainer_Ch2.mainloop:
	note_type 12, 12, 2
	octave 4
	note Ds, 2
	note D_, 2
	note Cs, 2
	note C_, 2
	octave 3
	note B_, 4
	note B_, 4
	note B_, 4
	note B_, 4
	note B_, 4
	note_type 12, 4, -7
	note As, 4
	note_type 12, 12, 2
	note G_, 2
	note Gs, 2
	note A_, 2
	note As, 2
	note B_, 4
	note B_, 4
	note B_, 4
	note B_, 4
	note B_, 4
	note_type 12, 3, -7
	note As, 4
	note_type 12, 12, 2
	sound_loop 0, gbs_rb_MeetEvilTrainer_Ch2.mainloop

gbs_rb_MeetEvilTrainer_Ch3_gbs:
	gbs_switch 2
gbs_rb_MeetEvilTrainer_Ch3:
	note_type 12, 1, 0
	rest 8
	octave 4
	note Fs, 1
	rest 1
	note F_, 1
	rest 1
gbs_rb_MeetEvilTrainer_Ch3.mainloop:
	note Fs, 1
	rest 3
	note Fs, 1
	rest 3
	note Fs, 1
	rest 3
	note As, 4
	sound_loop 0, gbs_rb_MeetEvilTrainer_Ch3.mainloop

	.align 4
	.global gbs_rb_meeteviltrainer_Header
gbs_rb_meeteviltrainer_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_MeetEvilTrainer_Ch1_gbs
	.int gbs_rb_MeetEvilTrainer_Ch2_gbs
	.int gbs_rb_MeetEvilTrainer_Ch3_gbs
