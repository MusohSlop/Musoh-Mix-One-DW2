#include "291_mpc.h"

/* Whole-function asm (exact-asm). The original bodies of these motion-compensation kernels
   (referenced through the _rix[8]/_ri0[8] tables) and of _copyAddRefImage/_copyRefImage are
   hand-scheduled MMI blocks: addi instead of addiu, mtsab/qfsrv byte alignment, explicitly
   filled delay slots, register use no compiler emits. Instruction text from the SLPM_620.05
   listing at each address; only the final jr $ra/nop is compiler-emitted. */

void _rix_000(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	sll	$11, $12, 0x1\n\
	li	$15, -1\n\
	mtsab	$13, 0\n\
.L_rix_000_1:\n\
	lq	$8, 0($5)\n\
	addi	$7, $7, -1\n\
	lq	$9, 0($6)\n\
	addu	$5, $5, $12\n\
	qfsrv	$10, $9, $8\n\
	pextlb	$8, $0, $10\n\
	pextub	$9, $0, $10\n\
	sq	$8, 0($14)\n\
	addu	$6, $6, $12\n\
	sq	$9, 16($14)\n\
	bgtz	$7, .L_rix_000_1\n\
	addu	$14, $14, $11\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$10, $15, $7\n\
	bnez	$10, .L_rix_000_1\n\
	daddu	$15, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_000(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	sll	$11, $12, 0x1\n\
	mtsab	$13, 0\n\
	li	$24, -1\n\
.L_ri0_000_1:\n\
	lw	$7, 8($4)\n\
	li	$15, -1\n\
.L_ri0_000_2:\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$9, $8, $8\n\
	pextlb	$8, $0, $9\n\
	sq	$8, 0($14)\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $12\n\
	addu	$14, $14, $11\n\
	bgtz	$7, .L_ri0_000_2\n\
	addu	$6, $6, $12\n\
	addiu	$5, $5, 320\n\
	addiu	$6, $6, 320\n\
	lw	$7, 12($4)\n\
	and	$10, $15, $7\n\
	bnez	$10, .L_ri0_000_2\n\
	daddu	$15, $0, $0\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	bnez	$24, .L_ri0_000_1\n\
	daddu	$24, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_001(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$24, 16($4)\n\
	lq	$8, 0($5)\n\
	sll	$12, $24, 0x1\n\
	lq	$9, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$10, $9, $8\n\
	pextlb	$8, $0, $10\n\
	li	$11, -1\n\
	beqz	$7, .L_rix_001_2\n\
	pextub	$9, $0, $10\n\
.L_rix_001_1:\n\
	addu	$5, $5, $24\n\
	addu	$6, $6, $24\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	qfsrv	$2, $15, $10\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	paddh	$2, $8, $10\n\
	paddh	$3, $9, $15\n\
	por	$8, $10, $0\n\
	por	$9, $15, $0\n\
	paddh	$2, $2, $25\n\
	paddh	$3, $3, $25\n\
	psrlh	$2, $2, 0x1\n\
	psrlh	$3, $3, 0x1\n\
	sq	$2, 0($14)\n\
	sq	$3, 16($14)\n\
	bgtz	$7, .L_rix_001_1\n\
	addu	$14, $14, $12\n\
.L_rix_001_2:\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_rix_001_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_001(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	li	$11, 1\n\
	sll	$24, $12, 0x1\n\
	mtsab	$13, 0\n\
.L_ri0_001_1:\n\
	lw	$7, 8($4)\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$8, $8, $8\n\
	ori	$11, $11, 0x8000\n\
	beqz	$7, .L_ri0_001_3\n\
	pextlb	$15, $0, $8\n\
.L_ri0_001_2:\n\
	addu	$5, $5, $12\n\
	addu	$6, $6, $12\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$10, $0, $8\n\
	addi	$7, $7, -1\n\
	paddh	$9, $10, $15\n\
	por	$15, $10, $0\n\
	paddh	$10, $9, $25\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_001_2\n\
	addu	$14, $14, $24\n\
.L_ri0_001_3:\n\
	psrah	$10, $11, 0xf\n\
	addiu	$5, $5, 320\n\
	lw	$7, 12($4)\n\
	addiu	$6, $6, 320\n\
	and	$10, $10, $7\n\
	bnez	$10, .L_ri0_001_2\n\
	andi	$11, $11, 0x7fff\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	andi	$10, $11, 0x1\n\
	bnez	$10, .L_ri0_001_1\n\
	andi	$11, $11, 0xfffe\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_010(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	li	$24, 1\n\
	lw	$9, 16($4)\n\
	sll	$8, $9, 0x1\n\
	li	$11, -1\n\
.L_rix_010_1:\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$2, $15, $10\n\
	qfsrv	$3, $10, $15\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	mtsab	$24, 0\n\
	qfsrv	$3, $3, $2\n\
	pextlb	$2, $0, $3\n\
	pextub	$3, $0, $3\n\
	paddh	$10, $10, $2\n\
	paddh	$15, $15, $3\n\
	paddh	$2, $10, $25\n\
	paddh	$3, $15, $25\n\
	psrlh	$2, $2, 0x1\n\
	psrlh	$3, $3, 0x1\n\
	sq	$2, 0($14)\n\
	sq	$3, 16($14)\n\
	addu	$5, $5, $9\n\
	addu	$6, $6, $9\n\
	bgtz	$7, .L_rix_010_1\n\
	addu	$14, $14, $8\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$12, $11, $7\n\
	bnez	$12, .L_rix_010_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_010(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	li	$24, 1\n\
	li	$12, -1\n\
	lw	$3, 16($4)\n\
	sll	$2, $3, 0x1\n\
.L_ri0_010_1:\n\
	lw	$7, 8($4)\n\
	li	$11, -1\n\
.L_ri0_010_2:\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $3\n\
	addu	$6, $6, $3\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	paddh	$10, $9, $8\n\
	paddh	$10, $10, $25\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_010_2\n\
	addu	$14, $14, $2\n\
	addiu	$5, $5, 320\n\
	addiu	$6, $6, 320\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_ri0_010_2\n\
	daddu	$11, $0, $0\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	bnez	$12, .L_ri0_010_1\n\
	daddu	$12, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_011(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	psllh	$25, $25, 0x1\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	li	$24, 1\n\
	lq	$8, 0($5)\n\
	lq	$9, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$10, $9, $8\n\
	qfsrv	$15, $8, $9\n\
	pextlb	$8, $0, $10\n\
	pextub	$9, $0, $10\n\
	li	$11, -1\n\
	mtsab	$24, 0\n\
	qfsrv	$15, $15, $10\n\
	pextlb	$10, $0, $15\n\
	pextub	$15, $0, $15\n\
	paddh	$8, $8, $10\n\
	beqz	$7, .L_rix_011_2\n\
	paddh	$9, $9, $15\n\
.L_rix_011_1:\n\
	addu	$5, $5, $12\n\
	addu	$6, $6, $12\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$2, $15, $10\n\
	qfsrv	$3, $10, $15\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	mtsab	$24, 0\n\
	qfsrv	$3, $3, $2\n\
	pextlb	$2, $0, $3\n\
	pextub	$3, $0, $3\n\
	paddh	$10, $10, $2\n\
	paddh	$15, $15, $3\n\
	paddh	$2, $8, $10\n\
	paddh	$3, $9, $15\n\
	por	$8, $10, $0\n\
	por	$9, $15, $0\n\
	paddh	$2, $2, $25\n\
	paddh	$3, $3, $25\n\
	psrlh	$2, $2, 0x2\n\
	psrlh	$3, $3, 0x2\n\
	sq	$2, 0($14)\n\
	sll	$10, $12, 0x1\n\
	sq	$3, 16($14)\n\
	bgtz	$7, .L_rix_011_1\n\
	addu	$14, $14, $10\n\
.L_rix_011_2:\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_rix_011_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_011(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	psllh	$25, $25, 0x1\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	li	$24, 1\n\
	li	$11, 1\n\
.L_ri0_011_1:\n\
	lw	$7, 8($4)\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addu	$5, $5, $12\n\
	ori	$11, $11, 0x8000\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	beqz	$7, .L_ri0_011_3\n\
	paddh	$15, $9, $8\n\
.L_ri0_011_2:\n\
	addu	$6, $6, $12\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $12\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	paddh	$10, $9, $8\n\
	paddh	$9, $10, $15\n\
	por	$15, $10, $0\n\
	paddh	$10, $9, $25\n\
	sll	$8, $12, 0x1\n\
	psrlh	$10, $10, 0x2\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_011_2\n\
	addu	$14, $14, $8\n\
.L_ri0_011_3:\n\
	psrah	$10, $11, 0xf\n\
	addiu	$5, $5, 320\n\
	lw	$7, 12($4)\n\
	addiu	$6, $6, 320\n\
	and	$10, $10, $7\n\
	bnez	$10, .L_ri0_011_2\n\
	andi	$11, $11, 0x7fff\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	andi	$10, $11, 0x1\n\
	bnez	$10, .L_ri0_011_1\n\
	andi	$11, $11, 0xfffe\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_100(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$9, 16($4)\n\
	sll	$8, $9, 0x1\n\
	li	$11, -1\n\
	mtsab	$13, 0\n\
.L_rix_100_1:\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	qfsrv	$2, $15, $10\n\
	pextlb	$10, $0, $2\n\
	pextub	$15, $0, $2\n\
	lq	$2, 0($14)\n\
	lq	$3, 16($14)\n\
	paddh	$2, $2, $10\n\
	paddh	$3, $3, $15\n\
	pcgth	$10, $2, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $2, $10\n\
	psrlh	$2, $10, 0x1\n\
	pcgth	$10, $3, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $3, $10\n\
	psrlh	$3, $10, 0x1\n\
	sq	$2, 0($14)\n\
	sq	$3, 16($14)\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $9\n\
	addu	$14, $14, $8\n\
	bgtz	$7, .L_rix_100_1\n\
	addu	$6, $6, $9\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$12, $11, $7\n\
	bnez	$12, .L_rix_100_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_100(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	li	$12, -1\n\
	lw	$3, 16($4)\n\
	sll	$2, $3, 0x1\n\
	mtsab	$13, 0\n\
.L_ri0_100_1:\n\
	lw	$7, 8($4)\n\
	li	$11, -1\n\
.L_ri0_100_2:\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $3\n\
	addu	$6, $6, $3\n\
	lq	$8, 0($14)\n\
	paddh	$10, $9, $8\n\
	pcgth	$9, $10, $0\n\
	psrlh	$9, $9, 0xf\n\
	paddh	$10, $10, $9\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_100_2\n\
	addu	$14, $14, $2\n\
	addiu	$5, $5, 320\n\
	addiu	$6, $6, 320\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_ri0_100_2\n\
	daddu	$11, $0, $0\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	bnez	$12, .L_ri0_100_1\n\
	daddu	$12, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_101(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	lq	$8, 0($5)\n\
	lq	$9, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$10, $9, $8\n\
	sll	$24, $12, 0x1\n\
	pextlb	$8, $0, $10\n\
	li	$11, -1\n\
	beqz	$7, .L_rix_101_2\n\
	pextub	$9, $0, $10\n\
.L_rix_101_1:\n\
	addu	$5, $5, $12\n\
	addu	$6, $6, $12\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	qfsrv	$2, $15, $10\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	paddh	$2, $8, $10\n\
	paddh	$3, $9, $15\n\
	por	$8, $10, $0\n\
	por	$9, $15, $0\n\
	paddh	$2, $2, $25\n\
	paddh	$3, $3, $25\n\
	psrlh	$2, $2, 0x1\n\
	psrlh	$3, $3, 0x1\n\
	lq	$10, 0($14)\n\
	lq	$15, 16($14)\n\
	paddh	$2, $2, $10\n\
	paddh	$3, $3, $15\n\
	pcgth	$10, $2, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $2, $10\n\
	psrlh	$2, $10, 0x1\n\
	pcgth	$10, $3, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $3, $10\n\
	psrlh	$3, $10, 0x1\n\
	sq	$2, 0($14)\n\
	sq	$3, 16($14)\n\
	bgtz	$7, .L_rix_101_1\n\
	addu	$14, $14, $24\n\
.L_rix_101_2:\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_rix_101_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_101(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	li	$11, 1\n\
	sll	$24, $12, 0x1\n\
	mtsab	$13, 0\n\
.L_ri0_101_1:\n\
	lw	$7, 8($4)\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$8, $8, $8\n\
	ori	$11, $11, 0x8000\n\
	beqz	$7, .L_ri0_101_3\n\
	pextlb	$15, $0, $8\n\
.L_ri0_101_2:\n\
	addu	$5, $5, $12\n\
	addu	$6, $6, $12\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$10, $0, $8\n\
	addi	$7, $7, -1\n\
	paddh	$9, $10, $15\n\
	por	$15, $10, $0\n\
	paddh	$10, $9, $25\n\
	psrlh	$10, $10, 0x1\n\
	lq	$8, 0($14)\n\
	paddh	$10, $10, $8\n\
	pcgth	$9, $10, $0\n\
	psrlh	$9, $9, 0xf\n\
	paddh	$10, $10, $9\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_101_2\n\
	addu	$14, $14, $24\n\
.L_ri0_101_3:\n\
	psrah	$10, $11, 0xf\n\
	addiu	$5, $5, 320\n\
	lw	$7, 12($4)\n\
	addiu	$6, $6, 320\n\
	and	$10, $10, $7\n\
	bnez	$10, .L_ri0_101_2\n\
	andi	$11, $11, 0x7fff\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	andi	$10, $11, 0x1\n\
	bnez	$10, .L_ri0_101_1\n\
	andi	$11, $11, 0xfffe\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_110(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	li	$24, 1\n\
	lw	$9, 16($4)\n\
	sll	$8, $9, 0x1\n\
	li	$11, -1\n\
.L_rix_110_1:\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$2, $15, $10\n\
	qfsrv	$3, $10, $15\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	mtsab	$24, 0\n\
	qfsrv	$3, $3, $2\n\
	pextlb	$2, $0, $3\n\
	pextub	$3, $0, $3\n\
	paddh	$10, $10, $2\n\
	paddh	$15, $15, $3\n\
	paddh	$2, $10, $25\n\
	paddh	$3, $15, $25\n\
	psrlh	$2, $2, 0x1\n\
	psrlh	$3, $3, 0x1\n\
	lq	$10, 0($14)\n\
	lq	$15, 16($14)\n\
	paddh	$2, $2, $10\n\
	paddh	$3, $3, $15\n\
	pcgth	$10, $2, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $2, $10\n\
	psrlh	$2, $10, 0x1\n\
	pcgth	$10, $3, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $3, $10\n\
	psrlh	$3, $10, 0x1\n\
	sq	$2, 0($14)\n\
	sq	$3, 16($14)\n\
	addu	$5, $5, $9\n\
	addu	$6, $6, $9\n\
	bgtz	$7, .L_rix_110_1\n\
	addu	$14, $14, $8\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$12, $11, $7\n\
	bnez	$12, .L_rix_110_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_110(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	li	$24, 1\n\
	li	$12, -1\n\
	lw	$3, 16($4)\n\
	sll	$2, $3, 0x1\n\
.L_ri0_110_1:\n\
	lw	$7, 8($4)\n\
	li	$11, -1\n\
.L_ri0_110_2:\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $3\n\
	addu	$6, $6, $3\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	paddh	$10, $9, $8\n\
	paddh	$10, $10, $25\n\
	psrlh	$10, $10, 0x1\n\
	lq	$8, 0($14)\n\
	paddh	$10, $10, $8\n\
	pcgth	$9, $10, $0\n\
	psrlh	$9, $9, 0xf\n\
	paddh	$10, $10, $9\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_110_2\n\
	addu	$14, $14, $2\n\
	addiu	$5, $5, 320\n\
	addiu	$6, $6, 320\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_ri0_110_2\n\
	daddu	$11, $0, $0\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	bnez	$12, .L_ri0_110_1\n\
	daddu	$12, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _rix_111(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	psllh	$25, $25, 0x1\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$7, 8($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$24, 16($4)\n\
	li	$12, 1\n\
	lq	$8, 0($5)\n\
	lq	$9, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$10, $9, $8\n\
	qfsrv	$15, $8, $9\n\
	pextlb	$8, $0, $10\n\
	pextub	$9, $0, $10\n\
	li	$11, -1\n\
	mtsab	$12, 0\n\
	qfsrv	$15, $15, $10\n\
	pextlb	$10, $0, $15\n\
	pextub	$15, $0, $15\n\
	paddh	$8, $8, $10\n\
	beqz	$7, .L_rix_111_2\n\
	paddh	$9, $9, $15\n\
.L_rix_111_1:\n\
	addu	$5, $5, $24\n\
	addu	$6, $6, $24\n\
	lq	$10, 0($5)\n\
	lq	$15, 0($6)\n\
	mtsab	$13, 0\n\
	qfsrv	$2, $15, $10\n\
	qfsrv	$3, $10, $15\n\
	pextlb	$10, $0, $2\n\
	addi	$7, $7, -1\n\
	pextub	$15, $0, $2\n\
	mtsab	$12, 0\n\
	qfsrv	$3, $3, $2\n\
	pextlb	$2, $0, $3\n\
	pextub	$3, $0, $3\n\
	paddh	$10, $10, $2\n\
	paddh	$15, $15, $3\n\
	paddh	$2, $8, $10\n\
	paddh	$3, $9, $15\n\
	por	$8, $10, $0\n\
	por	$9, $15, $0\n\
	paddh	$2, $2, $25\n\
	paddh	$3, $3, $25\n\
	psrlh	$2, $2, 0x2\n\
	psrlh	$3, $3, 0x2\n\
	lq	$10, 0($14)\n\
	lq	$15, 16($14)\n\
	paddh	$2, $2, $10\n\
	paddh	$3, $3, $15\n\
	pcgth	$10, $2, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $2, $10\n\
	psrlh	$2, $10, 0x1\n\
	pcgth	$10, $3, $0\n\
	psrlh	$10, $10, 0xf\n\
	paddh	$10, $3, $10\n\
	psrlh	$3, $10, 0x1\n\
	sq	$2, 0($14)\n\
	sll	$10, $24, 0x1\n\
	sq	$3, 16($14)\n\
	bgtz	$7, .L_rix_111_1\n\
	addu	$14, $14, $10\n\
.L_rix_111_2:\n\
	addiu	$5, $5, 128\n\
	addiu	$6, $6, 128\n\
	lw	$7, 12($4)\n\
	and	$10, $11, $7\n\
	bnez	$10, .L_rix_111_1\n\
	daddu	$11, $0, $0\n\
	.set reorder\n\
	" : : : "memory");
}

void _ri0_111(void *a)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	pnor	$25, $0, $0\n\
	psrlh	$25, $25, 0xf\n\
	psllh	$25, $25, 0x1\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	lw	$13, 4($4)\n\
	lw	$12, 16($4)\n\
	li	$24, 1\n\
	li	$11, 1\n\
.L_ri0_111_1:\n\
	lw	$7, 8($4)\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addu	$5, $5, $12\n\
	ori	$11, $11, 0x8000\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	beqz	$7, .L_ri0_111_3\n\
	paddh	$15, $9, $8\n\
.L_ri0_111_2:\n\
	addu	$6, $6, $12\n\
	ld	$8, 0($5)\n\
	ld	$9, 0($6)\n\
	pcpyld	$8, $9, $8\n\
	mtsab	$13, 0\n\
	qfsrv	$8, $8, $8\n\
	pextlb	$9, $0, $8\n\
	addi	$7, $7, -1\n\
	addu	$5, $5, $12\n\
	mtsab	$24, 0\n\
	qfsrv	$10, $0, $8\n\
	pextlb	$8, $0, $10\n\
	paddh	$10, $9, $8\n\
	paddh	$9, $10, $15\n\
	por	$15, $10, $0\n\
	paddh	$10, $9, $25\n\
	psrlh	$10, $10, 0x2\n\
	lq	$8, 0($14)\n\
	paddh	$10, $10, $8\n\
	pcgth	$9, $10, $0\n\
	psrlh	$9, $9, 0xf\n\
	paddh	$10, $10, $9\n\
	sll	$8, $12, 0x1\n\
	psrlh	$10, $10, 0x1\n\
	sq	$10, 0($14)\n\
	bgtz	$7, .L_ri0_111_2\n\
	addu	$14, $14, $8\n\
.L_ri0_111_3:\n\
	psrah	$10, $11, 0xf\n\
	addiu	$5, $5, 320\n\
	lw	$7, 12($4)\n\
	addiu	$6, $6, 320\n\
	and	$10, $10, $7\n\
	bnez	$10, .L_ri0_111_2\n\
	andi	$11, $11, 0x7fff\n\
	lw	$5, 20($4)\n\
	lw	$6, 24($4)\n\
	lw	$14, 0($4)\n\
	addiu	$5, $5, 64\n\
	addiu	$6, $6, 64\n\
	addiu	$14, $14, 128\n\
	andi	$10, $11, 0x1\n\
	bnez	$10, .L_ri0_111_1\n\
	andi	$11, $11, 0xfffe\n\
	.set reorder\n\
	" : : : "memory");
}

void _copyAddRefImage(u_long128 *dst, u_long128 *src, u_long128 *add)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	li	$12, 24\n\
	lui	$10, %%hi(_maxval)\n\
	addiu	$10, $10, %%lo(_maxval)\n\
	lq	$11, 0($10)\n\
.L_copyAddRefImage_1:\n\
	lq	$8, 0($5)\n\
	addi	$12, $12, -1\n\
	lq	$13, 0($6)\n\
	addiu	$4, $4, 16\n\
	lq	$9, 16($5)\n\
	paddh	$8, $8, $13\n\
	lq	$2, 16($6)\n\
	pminh	$8, $8, $11\n\
	paddh	$9, $9, $2\n\
	pmaxh	$8, $8, $0\n\
	pminh	$9, $9, $11\n\
	addiu	$5, $5, 32\n\
	pmaxh	$9, $9, $0\n\
	addiu	$6, $6, 32\n\
	ppacb	$10, $9, $8\n\
	bnez	$12, .L_copyAddRefImage_1\n\
	sq	$10, -16($4)\n\
	.set reorder\n\
	" : : : "memory");
}

void _copyRefImage(u_long128 *dst, u_long128 *src)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	li	$12, 24\n\
	lui	$10, %%hi(_maxval)\n\
	addiu	$10, $10, %%lo(_maxval)\n\
	lq	$11, 0($10)\n\
.L_copyRefImage_1:\n\
	lq	$8, 0($5)\n\
	addi	$12, $12, -1\n\
	pminh	$8, $8, $11\n\
	lq	$9, 16($5)\n\
	pmaxh	$8, $8, $0\n\
	pminh	$9, $9, $11\n\
	addiu	$5, $5, 32\n\
	pmaxh	$9, $9, $0\n\
	addiu	$4, $4, 16\n\
	ppacb	$10, $9, $8\n\
	bnez	$12, .L_copyRefImage_1\n\
	sq	$10, -16($4)\n\
	nop\n\
	nop\n\
	.globl	_maxval\n\
_maxval:\n\
	.word	0x00FF00FF\n\
	.word	0x00FF00FF\n\
	.word	0x00FF00FF\n\
	.word	0x00FF00FF\n\
	.set reorder\n\
	" : : : "memory");
}
