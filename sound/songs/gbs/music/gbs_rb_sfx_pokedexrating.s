	.include "asm/macros.inc"

@ Pokemon Red/Blue sound effect "Pokedex_Rating_1" (audio bank 1), converted from pret audio/sfx/pokedex_rating_1.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_sfx_Pokedex_Rating_1_Ch5_gbs:
	gbs_switch 0
	tempo 256	@ Gen 1 SFX tempo
	volume 7, 7
gbs_rb_sfx_Pokedex_Rating_1_Ch5:
	@ execute_music (no effect on music channels)
	@ tempo 256 (Gen 1 SFX channels always run at tempo 256)
	@ volume 7, 7 (set at the start)
	duty_cycle 2
	note_type 5, 11, 1
	octave 3
	note A_, 2
	note A_, 2
	note G_, 2
	note G_, 2
	note F_, 2
	note E_, 2
	note F_, 2
	note A_, 2
	octave 4
	note C_, 4
	note E_, 4
	octave 3
	note F_, 4
	sound_ret

gbs_rb_sfx_Pokedex_Rating_1_Ch6_gbs:
	gbs_switch 1
gbs_rb_sfx_Pokedex_Rating_1_Ch6:
	@ execute_music (no effect on music channels)
	duty_cycle 2
	note_type 5, 12, 2
	octave 5
	note F_, 2
	note E_, 1
	rest 1
	note D_, 2
	note C_, 1
	rest 1
	octave 4
	note As, 2
	octave 5
	note C_, 2
	note D_, 2
	note E_, 2
	note F_, 4
	note G_, 4
	note F_, 4
	sound_ret

gbs_rb_sfx_Pokedex_Rating_1_Ch7_gbs:
	gbs_switch 2
gbs_rb_sfx_Pokedex_Rating_1_Ch7:
	@ execute_music (no effect on music channels)
	note_type 5, 1, 0
	octave 5
	note C_, 1
	rest 1
	octave 4
	note F_, 2
	octave 5
	note C_, 1
	rest 1
	octave 4
	note As, 1
	rest 1
	note A_, 1
	rest 1
	note G_, 1
	rest 1
	note F_, 1
	rest 1
	note E_, 1
	rest 1
	octave 5
	note F_, 1
	rest 3
	note C_, 1
	rest 3
	octave 4
	note F_, 2
	rest 2
	sound_ret

	.align 4
	.global gbs_rb_sfx_pokedexrating_Header
gbs_rb_sfx_pokedexrating_Header:
	.byte 3	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_sfx_Pokedex_Rating_1_Ch5_gbs
	.int gbs_rb_sfx_Pokedex_Rating_1_Ch6_gbs
	.int gbs_rb_sfx_Pokedex_Rating_1_Ch7_gbs
