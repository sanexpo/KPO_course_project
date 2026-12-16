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
pas_literal_2       SDWORD 1
pas_literal_5       SDWORD 2
pas_literal_7       SDWORD 0

.code
pas_function_0:
          push ebp
          mov ebp, esp
          mov ecx, 1
pas_init_locals_0:
          push 0
          loop pas_init_locals_0
          push DWORD PTR [ebp+8]
          pop eax
          mov WORD PTR [ebp-4], ax
          push DWORD PTR pas_literal_2
          pop eax
          jmp pas_return_0
pas_return_0:
          mov esp, ebp
          pop ebp
          ret 4

pas_function_3:
          push ebp
          mov ebp, esp
          mov ecx, 2
pas_init_locals_3:
          push 0
          loop pas_init_locals_3
          push DWORD PTR pas_literal_5
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          call pas_function_0
          push eax
          push DWORD PTR pas_literal_2
          pop ecx
          pop eax
          add eax, ecx
          jo pas_overflow
          cmp eax, -128
          jl pas_overflow
          cmp eax, 127
          jg pas_overflow
          push eax
          pop eax
          mov BYTE PTR [ebp-8], al
          push DWORD PTR pas_literal_7
          pop eax
          jmp pas_return_3
pas_return_3:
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
          call pas_function_3
          push eax
          call ExitProcess
END pas_start
