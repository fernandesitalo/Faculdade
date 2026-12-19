.data
	inFixa: .asciiz
.text
.globl main
main:
	#Lendo a expressão de entrada
	li $v0, 8
	li $a1, 1000
	la $a0, inFixa
	syscall
	
	#print \n
	li $v0, 11
	li $a0, 10
	syscall	
							
	la $t1, inFixa  #Carrego o endereco de inFixa
	beginLoop:
		lb $t2, ($t1) #pego o caracter
		beq $t2, 10, finish1
		
		#chamo as funções para verificar o tipo do caracter
		move $a0, $t2
		jal isUpLetter
		beq $v0, 1, letter
		beq $t2, '(', openParent
		jal isOperator
		beq $v0, 1, operator
		beq $t2, ')', closeParent  
		j endifs
										
		letter:
			#print caracter
			li $v0, 11
			move $a0, $t2
			syscall
			j endifs
		openParent:
			#Push caracter
			subu $sp, $sp, 4
			sw $t2, ($sp) 
			j endifs
		operator:
			beq $sp, $zero, pushCaracter #Verifico se a pilha está vazia
			lw $a0, ($sp) #get top da pilha
			jal isOperator 
			beq $v0, 0, pushCaracter #verifico se é não um operador
			move $a1, $a0
			move $a0, $t2
			jal precedence
			beq $v0, 1, pushCaracter #verifico se o caracter de entreda tem prioridade sobre o do topo da pilha
			
			beginLoop1:
				beq $sp, $zero, endLoop1 #Verifico se a pilha está vazia
				lw $a0, ($sp) #get top da pilha
				jal isOperator
				beq $v0, 0, endLoop1 #verifico se não é um operador
				
				move $a1, $a0
				move $a0, $t2
				jal precedence
				beq $v0, 1, endLoop1 #verifico se o caracter de entreda tem prioridade sobre o do topo da pilha
				
				#print caracter
				li $v0, 11
				move $a0, $a1
				syscall
				
				#pop pilha
				addu $sp, $sp, 4
				
				j beginLoop1
			endLoop1:
				j pushCaracter
			
			pushCaracter:
				#Push caracter
				subu $sp, $sp, 4
				sw $t2, ($sp) 
				j endifs	
		closeParent:
			beginLoop2:
				lw $t3, ($sp) #Pego o topo da pilha
				beq $t3, '(', pop #se for igual a '(' saio do loop
				
				#print caracter
				li $v0, 11
				move $a0, $t3
				syscall
				
				#pop pilha
				addu $sp, $sp, 4
				
				j beginLoop2
			pop:
				addu $sp, $sp, 4
				j endifs
		endifs:
		add $t1, $t1, 1
		j beginLoop
	finish1:
	
	li, $v0, 10
	syscall
	
.end main

#Verifica se o caracter é um operador parametro em $a0
.globl isOperator
isOperator:
	
	beq $a0, '+', if0
	beq $a0, '-', if0
	beq $a0, '*', if0
	beq $a0, '/', if0
	beq $a0, '^', if0
	beq $a0, '%', if0
	j else0
	
	if0:
		li $v0, 1
		j endif0
	else0:
		li $v0, 0
		j endif0
	endif0:
	jr $ra 
.end isOperator

#Verifica se o caracter é uma letra, parametro em $a0
.globl isUpLetter
isUpLetter:
	
	bgt $a0, 64, if1
	j else1
	if1:
		blt $a0, 92, if2
		j else1
		if2:
			li $v0, 1
			j endif1
	else1:
		li $v0, 0
		
	endif1:
		jr $ra 
.end isUpLetter


#Verifica se o caracter em $a0 tem prioridade sobre o $a1
.globl precedence
precedence:
	move $t4, $a0
	move $t5, $a1
	move $t6, $ra
	
	move $a0, $t5   
	jal isOperator 
	beq $v0, 0, false
	beq $t4, '^', true
	beq $t5, '^', false
	beq $t4, '*', if3
	beq $t4, '/', if3
	beq $t4, '+', false
	beq $t4, '-', false
	j false
	if3:
		beq $t5, '*', false
		beq $t5, '/', false	
		j true
	true:
		li $v0, 1
		j finish	
	false:
		li $v0, 0
		j finish
		
	finish:
		jr $t6 
.end precedence