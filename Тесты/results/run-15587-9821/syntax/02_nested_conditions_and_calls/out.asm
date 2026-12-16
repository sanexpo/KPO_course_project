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
pas_literal_5       SDWORD 1
pas_literal_6       SDWORD 2
pas_literal_7       SDWORD 3
pas_literal_8       SDWORD 0
pas_literal_9       SDWORD 6

.code
pas_function_0:
          push ebp
          mov ebp, esp
          mov ecx, 2
pas_init_locals_0:
          push 0
          loop pas_init_locals_0
          push DWORD PTR [ebp+8]
          pop eax
          mov WORD PTR [ebp-4], ax
          push DWORD PTR [ebp+12]
          pop eax
          mov WORD PTR [ebp-8], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          movsx eax, WORD PTR [ebp-8]
          push eax
          pop ecx
          pop eax
          add eax, ecx
          jo pas_overflow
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
          ret 8

pas_function_3:
          push ebp
          mov ebp, esp
          mov ecx, 1
pas_init_locals_3:
          push 0
          loop pas_init_locals_3
          push DWORD PTR pas_literal_5
          push DWORD PTR pas_literal_6
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          call pas_function_0
          push eax
          push DWORD PTR pas_literal_7
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          call pas_function_0
          push eax
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_8
          pop ecx
          pop eax
          cmp eax, ecx
          jg pas_cmp_true_2
          mov eax, 0
          jmp pas_cmp_end_2
pas_cmp_true_2:
          mov eax, 1
pas_cmp_end_2:
          push eax
          pop eax
          test eax, eax
          jz pas_else_1
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_9
          pop ecx
          pop eax
          cmp eax, ecx
          je pas_cmp_true_4
          mov eax, 0
          jmp pas_cmp_end_4
pas_cmp_true_4:
          mov eax, 1
pas_cmp_end_4:
          push eax
          pop eax
          test eax, eax
          jz pas_else_3
          movsx eax, WORD PTR [ebp-4]
          push eax
          push 2
          call pas_print
          jmp pas_end_3
pas_else_3:
pas_end_3:
          jmp pas_end_1
pas_else_1:
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_8
          pop ecx
          pop eax
          cmp eax, ecx
          je pas_cmp_true_6
          mov eax, 0
          jmp pas_cmp_end_6
pas_cmp_true_6:
          mov eax, 1
pas_cmp_end_6:
          push eax
          pop eax
          test eax, eax
          jz pas_else_5
pas_else_5:
pas_end_1:
          push DWORD PTR pas_literal_8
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
