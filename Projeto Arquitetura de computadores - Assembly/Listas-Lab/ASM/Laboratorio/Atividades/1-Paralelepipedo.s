.data
strA:	.ascii 	"Paralelopipedo\n"
	.asciiz "Entre com o valor de A: "
strB:	.asciiz	"Entre com o valor de B: "
strC:	.asciiz	"Entre com o valor de C: " 

strArea: 	.asciiz "Valor da area: "
strVolume: 	.asciiz "\nValor da volume: "

intA: 	.word 	0
intB: 	.word 	0
intC: 	.word 	0

intArea:	.word 	1
intVolume:	.word 	1

	
.text
.globl main

main:


li $v0, 4 			# call code for print string
la $a0, strA 			# addr of NULL terminated string
syscall 			# system call

li $v0, 5 			# call code for read integer
syscall 			# system call (response in $v0)
sw $v0, intA





li $v0, 4 			# call code for print string
la $a0, strB 			# addr of NULL terminated string
syscall 			# system call

li $v0, 5 			# call code for read integer
syscall 			# system call (response in $v0)
sw $v0, intB





li $v0, 4 			# call code for print string
la $a0, strC 			# addr of NULL terminated string
syscall 			# system call

li $v0, 5 			# call code for read integer
syscall 			# system call (response in $v0)
sw $v0, intC


lw $t0, intA
lw $t1, intB
lw $t2, intC










mul $t4, $t0, $t1
mul $t5, $t0, $t2
mul $t6, $t1, $t2

add $t7, $t4, $t5
add $t7, $t7, $t6
add $t7, $t7, $t7

sw $t7, intArea
li $v0, 4 			# call code for print string
la $a0, strArea 		# addr of NULL terminated string
syscall 

li $v0, 1			# call code for print string
lw $a0, intArea 		# addr of NULL terminated string
syscall 
   







mul $t3, $t0, $t1
mul $t3, $t3, $t2 

sw $t3, intVolume
li $v0, 4 			# call code for print string
la $a0, strVolume 		# addr of NULL terminated string
syscall 

li $v0, 1 			# call code for print string
lw $a0, intVolume 		# addr of NULL terminated string
syscall 





li $v0, 10 			# call code for terminate
syscall 			# system call

.end main