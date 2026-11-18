| cpxstart.S - start of the FCOLOUR.CPX (MIT licence, (c) 2026 Francis C Bullen)
|
| XControl jumps to the first byte of the TEXT segment with the XCPB
| pointer on the stack: cpx_init(xcpb). mkcpx.py points the first
| instruction at the marker below if the linker put a MiNT header first.
|
| XControl was compiled with Turbo C: ints are 16 bits (we build with
| -mshort), pointers come back in A0 (and D0, to be safe), and D2/A2 are
| scratch (we build with -ffixed-d2 -ffixed-a2 so gcc never keeps
| anything there across a call into XControl or the AES).

#ifdef __ELF__
#define SYM(x) x			/* the ELF toolchain: no underscores */
#else
#define SYM(x) _##x
#endif

	.text
	.globl	_start
	.globl	_cpxstart
_start:
_cpxstart:
	bra.s	1f
	.ascii	"TMZX"			| mkcpx.py looks for this
1:	move.l	4(sp),-(sp)		| XCPB *
	jsr	SYM(cpx_init)
	addq.l	#4,sp
	move.l	SYM(cpx_ret),d0		| the CPXINFO * (or 1 at boot)
	move.l	d0,a0
	rts

| void *xcall_p(void *fn, void *arg): XControl's functions that hand back
| a pointer (GetFirstRect, GetNextRect) do it in A0, as Turbo C does;
| gcc wants it in D0. One pointer argument (or none: the callee ignores it).
	.globl	SYM(xcall_p)
SYM(xcall_p):
	move.l	4(sp),a1		| the function
	move.l	8(sp),-(sp)		| its argument
	jsr	(a1)
	addq.l	#4,sp
	move.l	a0,d0
	rts

| CPX_Save writes into the start of the DATA segment: the saved colours
| live here, first. 2 + 2 + 2 + 256 * 3 * 2 = 1542 bytes.
	.data
	.globl	SYM(save_area)
	.even
SYM(save_area):
	.word	0			| magic: 0x545A (TZ) once saved
	.word	0			| pens saved
	.word	0			| theme
	.skip	1536			| r, g, b (0-1000) for each pen
