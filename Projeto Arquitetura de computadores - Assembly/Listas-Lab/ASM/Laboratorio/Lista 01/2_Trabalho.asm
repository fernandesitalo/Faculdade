#Exercício 02
#Escrever um programa que determina o trabalho realizado por um motor a pistão, fornecendo uma força de 1000 N em 
#uma distância de 15 centímetros. A seguinte fórmula é usada para determinar o trabalho (W) realizado: 
#Onde F é a força fornecida pelo pistão em Newtons. d é a distância que o pistão se move em metros. 
.data
	strMns:		.asciiz 	"Trabalho: "
	fltForca: 	.float 	1000
	fltDist: 	.float 	0.15
.text
.globl main
main:
	l.s $f1, fltForca
	l.s $f2, fltDist
	
	mul.s $f0, $f1, $f2
	
	li $v0, 2
	mov.s $f12, $f0
	syscall
	
	li $v0, 10
	syscall   	
	
	#l.s 
	# $t1 = 1000 and $t2 = 15
	#la $a0, dblForca
	#l.d $f2, 0($a0)
	#la $a0, dblDist
	#l.d $f4, 0($a0)
	#li $t0, 0x3e19999a
	#mtc1 $t0, $f2
	
	#mov.s $f12, $f2
	#li $v0, 1
	#syscall
	
	#li $t0, 0x447a0000
	#mtc1 $t0, $f4
	
	#mov.s $f12, $f4
	#li $v0, 2
	#syscall
	
	# $f0 = $f1 * $f2 and intResult = $t0
	#mul.s $f0, $f2, $f4
	#s.d $f0, dblResult
	#mov.s $f12, $f0
	#li $v0, 2
	#syscall
	
	
	#ptint strMns
	#li $v0, 4
	#la $a0, strMns
	#syscall
	
	#ptint intResult
	#li $v0, 3
	#l.d $f12, dblResult
	#syscall
	
	# end program
	#li $v0, 10
	#syscall
.end main
