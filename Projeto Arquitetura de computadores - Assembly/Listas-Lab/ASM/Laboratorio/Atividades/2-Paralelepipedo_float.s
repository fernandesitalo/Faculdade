.data
	strA:	.ascii 	"Paralelopipedo\n"
		.asciiz "Entre com o valor de A: "
	strB:	.asciiz	"Entre com o valor de B: "
	strC:	.asciiz	"Entre com o valor de C: " 

	strArea: 	.asciiz "Valor da area: "
	strVolume: 	.asciiz "\nValor da volume: "

	intA: 	.double 	0.0
	intB: 	.double 	0.0
	intC: 	.double 	0.0

	intArea:	.double 	0.0
	intVolume:	.double 	0.0	
.text
.globl main
main:

	li $v0, 4 			# call code for print string
	la $a0, strA 		# addr of NULL terminated string
	syscall 			# system call

	li $v0, 7 			# call code for read integer
	syscall 			# system call (response in $v0)
	s.d $f0, intA


	li $v0, 4 			# call code for print string
	la $a0, strB 			# addr of NULL terminated string
	syscall 			# system call

	li $v0, 7 			# call code for read integer
	syscall 			# system call (response in $v0)
	s.d $f0, intB


	li $v0, 4 			# call code for print string
	la $a0, strC 			# addr of NULL terminated string
	syscall 			# system call

	li $v0, 7 			# call code for read integer
	syscall 			# system call (response in $v0)
	s.d $f0, intC


	#carrego da memória para os registradores
	ld $f2, intA
	ld $f3, intB
	ld $f4, intC

	#
	mul.s $f4, $f0, $f1
	mul.s $f5, $f0, $f2
	mul.s $f6, $f1, $f2

	add.s $f7, $f4, $f5
	add.s $f7, $f7, $f6
	add.s $f7, $f7, $f7
	
	sd $f7, intArea
	
	li $v0, 4 			# call code for print string
	la $a0, strArea 		# addr of NULL terminated string
	syscall 

	li $v0, 3			# call code for print string
	l.d $f12, intArea 		# addr of NULL terminated string
	syscall 
   
	mul.d $f3, $f0, $f1
	mul.d $f3, $f3, $f2 

	s.d $f3, intVolume
	
	li $v0, 4 			# call code for print string
	la $a0, strVolume 		# addr of NULL terminated string
	syscall 

	li $v0, 3 			# call code for print string
	l.d $f12, intVolume 		# addr of NULL terminated string
	syscall 	


	li $v0, 10 			# call code for terminate
	syscall 			# system call

.end main
