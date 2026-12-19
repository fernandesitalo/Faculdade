.data
	vet: 		.word 		0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	strVet: 	.asciiz 	"\n\nVetor ordenado:\n"
	strMedia: 	.asciiz 	"\n\nMedia: "
.text
.globl main
main:
	#reading
	li $t0, 0
	la $t1, vet
	beginLoop:
		li $v0, 5
		syscall
		
		sw $v0, ($t1)
		add $t1, $t1, 4
		add $t0, $t0, 1
		
		blt $t0, 10, beginLoop
	
	#sorting
	la $t1, vet
	li $t9, 10
	loopMain:
		li $t0, 0
		loopSecond:
			# $t3 = vet[i] , $t4 = vet[i + 1]
			mul $t2, $t0, 4
			add $t2, $t1, $t2 
			lw $t3, ($t2)
			add $t5, $t2, 4
			lw $t4, ($t5)
			
			bgt $t3, $t4, if
			j endif
			 
			if:
				sw $t4, ($t2)
				sw $t3, ($t5) 
				j endif
			endif:
			add $t0, $t0, 1
			sub $t8, $t9, 1
			blt $t0, $t8, loopSecond
			
		sub $t9, $t9, 1
		bgt $t9, 1, loopMain
	
	
	#printing vet
	la $t1, vet
	li $t0, 0
	
	li $v0, 4
	la $a0, strVet
	syscall
	
	loopPrint:
		li $v0, 1
		lw $a0, ($t1)
		syscall
		
		li $v0, 11
		li $a0, 10
		syscall 
		
		add $t1, $t1, 4
		add $t0, $t0, 1
		
		blt $t0, 10, loopPrint
		
	
	#Media				
	la $t1, vet
	li $t0, 0
	li $t3, 0
	
	li $v0, 4
	la $a0, strMedia
	syscall
	
	loopMedia:
		lw $t2, ($t1)
		add $t3, $t3, $t2
	
		add $t1, $t1, 4
		add $t0, $t0, 1
		
		blt $t0, 10, loopMedia
		
	
	div $a0, $t3, 10
	li $v0, 1
	syscall
													
	li, $v0, 10
	syscall
	
.end main
