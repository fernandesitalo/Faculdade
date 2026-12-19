section .data
	p DB "OI"
	ln_p equ $-p
	y DD '1'

section .bss
	x RESB 2
	
section .text

global _start

_start:
	
	mov eax, '2'
	sub eax, '0'
	inc eax
	add eax, '0'

	mov [x], eax
	jmp outro
	

outro:
	mov eax, [x]
	sub eax, '0'
	inc eax
	add eax, '0'

	mov [x], eax

	mov eax, 4
	mov ebx, 1
	mov ecx, x
	mov edx, 2
	int 0x80

	mov eax, 4
	mov ebx, 1
	mov edx, 2
	mov ecx, y
	int 0x80
	mov eax, x
	
	cmp ecx,eax
	jl outro
	jmp sair

sair:
	mov eax, 1
	int 0x80


oi:
	mov eax, 4
	mov ebx, 1	
	mov edx, ln_p
	mov ecx, p
	int 0x80
	;jmp sair





