.data
	strMsn: 	.asciiz 	"Valor: "
	strMenor: 	.asciiz 	"\nMenor: "
	strMaior: 	.asciiz 	"\nMaior: "
.text
.global main
main:
	li $t0, 65535
	li $t1, -1
	
	beginLoop:
		li $v0, 4
		la $a0, strMsn
		syscall
		
		li $v0, 5
		syscall
		move $t2, $v0
		
		blt $t2, 0, fim
				 		 
		bgt $t0, $t2, menor
		blt $t1, $t2, maior
		j beginLoop
		menor:
			move $t0, $t2
		maior:
			move $t1, $t2
		
		j beginLoop
	fim: 	
	
	li $v0, 4
	la $a0, strMenor
	syscall
	li $v0, 1
	move $a0, $t0
	syscall 
	
	
	li $v0, 4
	la $a0, strMaior
	syscall
	li $v0, 1
	move $a0, $t1
	syscall
	
	li $v0, 10
	syscall
	
.end main
