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
pas_literal_4       SDWORD 0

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
          movsx eax, WORD PTR [ebp-4]
          push eax
          pop eax
          jmp pas_return_0
pas_return_0:
          mov esp, ebp
          pop ebp
          ret 4

pas_function_2:
          push ebp
          mov ebp, esp
          mov ecx, 1
pas_init_locals_2:
          push 0
          loop pas_init_locals_2
          push DWORD PTR pas_literal_4
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          pop eax
          jmp pas_return_2
pas_return_2:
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
          call pas_function_2
          push eax
          call ExitProcess
END pas_start
