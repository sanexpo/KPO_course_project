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
pas_literal_2       SDWORD 8
pas_literal_3       SDWORD 1
pas_literal_4       SDWORD 2
pas_literal_5       SDWORD 3
pas_literal_6       SDWORD 4
pas_literal_7       SDWORD 0

.code
pas_function_0:
          push ebp
          mov ebp, esp
          mov ecx, 1
pas_init_locals_0:
          push 0
          loop pas_init_locals_0
          push DWORD PTR pas_literal_2
          pop eax
          mov WORD PTR [ebp-4], ax
          push DWORD PTR pas_literal_3
          push DWORD PTR pas_literal_4
          pop ecx
          pop eax
          add eax, ecx
          jo pas_overflow
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          push DWORD PTR pas_literal_5
          pop ecx
          pop eax
          sub eax, ecx
          jo pas_overflow
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          push DWORD PTR pas_literal_6
          pop ecx
          pop eax
          imul eax, ecx
          jo pas_overflow
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          push DWORD PTR pas_literal_4
          pop ecx
          pop eax
          test ecx, ecx
          jz pas_div_zero
          cmp eax, 80000000h
          jne pas_divide_1
          cmp ecx, -1
          je pas_overflow
pas_divide_1:
          cdq
          idiv ecx
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_3
          pop ecx
          pop eax
          cmp ecx, 16
          jae pas_bad_shift
          mov edx, eax
          shl eax, cl
          push eax
          sar eax, cl
          cmp eax, edx
          pop eax
          jne pas_overflow
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_3
          pop ecx
          pop eax
          cmp ecx, 16
          jae pas_bad_shift
          test eax, eax
          jns pas_shift_right_2
          mov edx, 1
          shl edx, cl
          dec edx
          add eax, edx
pas_shift_right_2:
          sar eax, cl
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          pop eax
          mov WORD PTR [ebp-4], ax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_3
          pop ecx
          pop eax
          cmp eax, ecx
          jl pas_cmp_true_4
          mov eax, 0
          jmp pas_cmp_end_4
pas_cmp_true_4:
          mov eax, 1
pas_cmp_end_4:
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_4
          pop ecx
          pop eax
          cmp eax, ecx
          jle pas_cmp_true_5
          mov eax, 0
          jmp pas_cmp_end_5
pas_cmp_true_5:
          mov eax, 1
pas_cmp_end_5:
          push eax
          pop ecx
          pop eax
          and eax, ecx
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_5
          pop ecx
          pop eax
          cmp eax, ecx
          jg pas_cmp_true_6
          mov eax, 0
          jmp pas_cmp_end_6
pas_cmp_true_6:
          mov eax, 1
pas_cmp_end_6:
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_6
          pop ecx
          pop eax
          cmp eax, ecx
          jge pas_cmp_true_7
          mov eax, 0
          jmp pas_cmp_end_7
pas_cmp_true_7:
          mov eax, 1
pas_cmp_end_7:
          push eax
          pop ecx
          pop eax
          and eax, ecx
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_7
          pop ecx
          pop eax
          cmp eax, ecx
          jnz pas_cmp_true_8
          mov eax, 0
          jmp pas_cmp_end_8
pas_cmp_true_8:
          mov eax, 1
pas_cmp_end_8:
          push eax
          pop ecx
          pop eax
          and eax, ecx
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_5
          pop ecx
          pop eax
          cmp eax, ecx
          je pas_cmp_true_9
          mov eax, 0
          jmp pas_cmp_end_9
pas_cmp_true_9:
          mov eax, 1
pas_cmp_end_9:
          push eax
          pop eax
          xor eax, 1
          push eax
          pop ecx
          pop eax
          and eax, ecx
          push eax
          pop ecx
          pop eax
          or eax, ecx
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
          push DWORD PTR pas_literal_7
          push 3
          call pas_print
pas_end_3:
          push DWORD PTR pas_literal_7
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
