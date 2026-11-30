	.include "asm/macros.inc"

@ Pokemon Red/Blue sound effect "Pokeflute" (audio bank 1), converted from pret audio/sfx/pokeflute.asm
@ by pokered2gbs.py. Do not edit by hand, convert again instead.

	.section .rodata
	.align 1

gbs_rb_sfx_Pokeflute_Ch3_gbs:
	gbs_switch 2
	tempo 256	@ Gen 1 SFX tempo
	volume 7, 7
gbs_rb_sfx_Pokeflute_Ch3:
	vibrato 16, 1, 4
	note_type 12, 1, 0
	octave 5
	note E_, 2
	note F_, 2
	note G_, 4
	note A_, 2
	note G_, 2
	octave 6
	note C_, 4
	note C_, 2
	note D_, 2
	note C_, 2
	octave 5
	note G_, 2
	note A_, 2
	note F_, 2
	note G_, 8
	rest 12
	sound_ret

	.align 4
	.global gbs_rb_sfx_pokeflute_Header
gbs_rb_sfx_pokeflute_Header:
	.byte 1	@ NumTrks
	.byte 0	@ NumBlks
	.byte 0	@ Priority
	.byte 0	@ Reverb

	.int voicegroup000

	.int gbs_rb_sfx_Pokeflute_Ch3_gbs
