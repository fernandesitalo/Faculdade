section .bss



sectin .data


endl equ 10

global main
main:


	val_form:
		dec eax
		jz erro
		cmp eax,6
		ja erro
		mov ecx,eax
		mov esi,0
		
	val_car:
		mov al,[num+esi]
		sub al,48
		cmp al,9
		ja erro
		mov [num+esi],al
		inc esi
		cmp esi,ecx
		jne val_car
		
	format_n:
		mov esi,0
		mov eax,0
		mov ebx,10
		
		LOOP:
			mul ebx
			mov edx,0
			mov al,[num+esi]
			add eax,edx
			dec ecx
			jz sai_val
			inc esi
		jmp LOOP

mov ebx,0
mov eax,1
int 0x80
