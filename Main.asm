;LoganF
;Dice game main

.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword
INCLUDE Irvine32.inc
Include LoganF.inc

.data


.code
main proc
	INVOKE GetStdHandle, STD_OUTPUT_HANDLE
	call passOut

	invoke getstdhandle, std_input_handle
	call passIn

	call randomize

start::
	call mainMenu

gameLoop:
	call gameMenu
	jmp gameLoop

conclusion::
	invoke ExitProcess,0
main endp
end main
