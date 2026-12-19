.data
	strPi: .asciiz "PI = "
	flt0: .float 4
	flt1: .float 1
	flt2: .float -0.333333333
	flt3: .float 0.2
	flt4: .float -0,14285714285714285714285714285714
	flt5: .float 0.1111111111
.text
.globl main
main:
	l.s $f1, flt1
	l.s $f2, flt2
	l.s $f3, flt3
	l.s $f4, flt4
	l.s $f5, flt5
	l.s $f6, flt0

	add.s $f0, $f1, $f2
	mul.s $f10, $f0, $f6

	add.s $f0, $f1, $f2
	add.s $f0, $f0, $f3
	mul.s $f0, $f0, $f6
	add.s $f10, $f10, $f0
	
	add.s $f0, $f1, $f2
	add.s $f0, $f0, $f3
	add.s $f0, $f0, $f4
	mul.s $f0, $f0, $f6
	add.s $f10, $f10, $f0
	
	add.s $f0, $f1, $f2
	add.s $f0, $f0, $f3
	add.s $f0, $f0, $f4
	add.s $f0, $f0, $f5
	mul.s $f0, $f0, $f6
	add.s $f10, $f10, $f0
		
	li $v0, 4
	la $a0, strPi
	syscall
	li $v0, 2
	mov.s $f12, $f0
	syscall
	
	li $v0, 10
	syscall 
.end main 
