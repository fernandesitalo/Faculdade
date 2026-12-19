.data
	strY: 		.asciiz 	"Digite Y: "
	strResultado:	.asciiz		"Raiz = "	
	num2:		.float		2.0
.text
.global main
main:
	li $v0, 4
	la $a0, strY
	syscall
	
	li $v0, 6
	syscall
	mov.d $f8, $f0 
	
	li $t4, 1
	li $t7, 20
	l.s $f9, num2
	mov.s $f1, $f8
	div.s $f1, $f1, $f9
	
	beginLoop:
		mov.s $f2, $f1
		mul.s $f1, $f1, $f1		
		sub.s $f5, $f1, $f8
		mul.s $f6, $f2, $f9
		div.s $f5, $f5, $f6
		sub.s $f2, $f2, $f5
		mov.s $f1, $f2 
		add $t4, $t4, 1
		blt $t4, $t7, beginLoop
			
	li $v0, 4
	la $a0, strResultado
	syscall
	
	li $v0, 2
	mov.s $f12, $f1
	syscall	
	
	li $v0, 10
	syscall
	
.end main