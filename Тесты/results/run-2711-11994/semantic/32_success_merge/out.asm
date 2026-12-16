.586
.model flat, stdcall
ExitProcess         PROTO :DWORD
pas_init            PROTO
pas_print           PROTO :DWORD, :DWORD
pas_read            PROTO :DWORD, :DWORD
pas_copy            PROTO :DWORD, :DWORD
pas_concat          PROTO :DWORD, :DWORD, :DWORD
pas_str_compare     PROTO :DWORD, :DWORD
pas_fail            PROTO :DWORD

.const
pas_literal_2       SDWORD 2
pas_literal_4       SDWORD 0
pas_literal_5       SDWORD 10

.code
pas_function_0:
          push ebp
          mov ebp, esp
          mov ecx, 2
pas_init_locals_0:
          push 0
          loop pas_init_locals_0
          push DWORD PTR pas_literal_2
          pop eax
          mov WORD PTR [ebp-4], ax
          lea eax, [ebp-8]
          push eax
          push 6
          call pas_read
          movzx eax, BYTE PTR [ebp-8]
          push eax
          pop eax
          test eax, eax
          jz pas_else_1
          push DWORD PTR pas_literal_4
          pop eax
          mov WORD PTR [ebp-4], ax
          jmp pas_end_1
pas_else_1:
          push DWORD PTR pas_literal_2
          pop eax
          mov WORD PTR [ebp-4], ax
pas_end_1:
          push DWORD PTR pas_literal_5
          movsx eax, WORD PTR [ebp-4]
          push eax
          pop ecx
          pop eax
          test ecx, ecx
          jz pas_div_zero
          cmp eax, 80000000h
          jne pas_divide_2
          cmp ecx, -1
          je pas_overflow
pas_divide_2:
          cdq
          idiv ecx
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          pop eax
          jmp pas_return_0
pas_return_0:
          mov esp, ebp
          pop ebp
          ret 0

pas_div_zero:
          push 1
          call pas_fail
pas_overflow:
          push 2
          call pas_fail
pas_bad_shift:
          push 3
          call pas_fail
pas_start:
          call pas_init
          call pas_function_0
          push eax
          call ExitProcess
END pas_start
