.586
.model flat, stdcall
pas_init            PROTO
pas_print           PROTO :DWORD, :DWORD
pas_read            PROTO :DWORD, :DWORD
pas_copy            PROTO :DWORD, :DWORD
pas_concat          PROTO :DWORD, :DWORD, :DWORD
pas_str_compare     PROTO :DWORD, :DWORD
pas_fail            PROTO :DWORD

.const
pas_literal_5       SDWORD 0
pas_literal_8       BYTE 1
pas_literal_10      BYTE "Hello, ",0
pas_literal_12      BYTE "PAS-2026",0
pas_literal_14      BYTE "!",0
pas_literal_16      BYTE "none",0
pas_literal_17      BYTE "Введите число: ",0
pas_literal_18      SDWORD 3
pas_literal_19      SDWORD 1
pas_literal_20      BYTE "Сумма: ",0
pas_literal_21      BYTE 10,0
pas_literal_22      BYTE "Сдвиг влево: ",0
pas_literal_23      BYTE "Сдвиг вправо: ",0
pas_literal_25      BYTE "Результат конкатенации: ",0
pas_literal_28      BYTE "Строки различаются",10,0
pas_literal_29      BYTE "Строки равны x или 0",10,0
pas_literal_30      BYTE "Флаг истина",10,0
pas_literal_31      BYTE "Флаг ложь",10,0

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
          mov ecx, 388
pas_init_locals_3:
          push 0
          loop pas_init_locals_3
          push DWORD PTR pas_literal_5
          pop eax
          mov WORD PTR [ebp-4], ax
          push DWORD PTR pas_literal_5
          pop eax
          mov WORD PTR [ebp-8], ax
          movzx eax, BYTE PTR pas_literal_8
          push eax
          pop eax
          mov BYTE PTR [ebp-12], al
          push OFFSET pas_literal_10
          lea ecx, [ebp-268]
          push ecx
          call pas_copy
          push OFFSET pas_literal_12
          lea ecx, [ebp-524]
          push ecx
          call pas_copy
          push OFFSET pas_literal_14
          lea ecx, [ebp-780]
          push ecx
          call pas_copy
          push OFFSET pas_literal_16
          lea ecx, [ebp-1036]
          push ecx
          call pas_copy
          push OFFSET pas_literal_17
          push 5
          call pas_print
          lea eax, [ebp-4]
          push eax
          push 2
          call pas_read
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_18
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          call pas_function_0
          push eax
          push DWORD PTR pas_literal_19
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
          mov WORD PTR [ebp-8], ax
          push OFFSET pas_literal_20
          push 5
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push 2
          call pas_print
          push OFFSET pas_literal_21
          push 5
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push DWORD PTR pas_literal_19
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
          mov WORD PTR [ebp-8], ax
          push OFFSET pas_literal_22
          push 5
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push 2
          call pas_print
          push OFFSET pas_literal_21
          push 5
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push DWORD PTR pas_literal_19
          pop ecx
          pop eax
          cmp ecx, 16
          jae pas_bad_shift
          test eax, eax
          jns pas_shift_right_1
          mov edx, 1
          shl edx, cl
          dec edx
          add eax, edx
pas_shift_right_1:
          sar eax, cl
          cmp eax, -32768
          jl pas_overflow
          cmp eax, 32767
          jg pas_overflow
          push eax
          pop eax
          mov WORD PTR [ebp-8], ax
          push OFFSET pas_literal_23
          push 5
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push 2
          call pas_print
          push OFFSET pas_literal_21
          push 5
          call pas_print
          lea eax, [ebp-268]
          push eax
          lea eax, [ebp-524]
          push eax
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          lea eax, [ebp-1296]
          push eax
          call pas_concat
          push eax
          lea ecx, [ebp-1036]
          push ecx
          call pas_copy
          lea eax, [ebp-1036]
          push eax
          lea eax, [ebp-780]
          push eax
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          lea eax, [ebp-1552]
          push eax
          call pas_concat
          push eax
          lea ecx, [ebp-1036]
          push ecx
          call pas_copy
          push OFFSET pas_literal_25
          push 5
          call pas_print
          lea eax, [ebp-1036]
          push eax
          push 5
          call pas_print
          push OFFSET pas_literal_21
          push 5
          call pas_print
          lea eax, [ebp-268]
          push eax
          lea eax, [ebp-524]
          push eax
          mov eax, [esp+0]
          mov edx, [esp+4]
          mov [esp+0], edx
          mov [esp+4], eax
          call pas_str_compare
          push eax
          pop eax
          mov WORD PTR [ebp-1040], ax
          movsx eax, WORD PTR [ebp-1040]
          push eax
          push DWORD PTR pas_literal_5
          pop ecx
          pop eax
          cmp eax, ecx
          jnz pas_cmp_true_3
          mov eax, 0
          jmp pas_cmp_end_3
pas_cmp_true_3:
          mov eax, 1
pas_cmp_end_3:
          push eax
          movsx eax, WORD PTR [ebp-4]
          push eax
          push DWORD PTR pas_literal_5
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
          xor eax, 1
          push eax
          pop ecx
          pop eax
          and eax, ecx
          push eax
          pop eax
          test eax, eax
          jz pas_else_2
          push OFFSET pas_literal_28
          push 5
          call pas_print
          jmp pas_end_2
pas_else_2:
          push OFFSET pas_literal_29
          push 5
          call pas_print
pas_end_2:
          movzx eax, BYTE PTR [ebp-12]
          push eax
          movzx eax, BYTE PTR pas_literal_8
          push eax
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
          movsx eax, WORD PTR [ebp-1040]
          push eax
          push DWORD PTR pas_literal_5
          pop ecx
          pop eax
          cmp eax, ecx
          je pas_cmp_true_7
          mov eax, 0
          jmp pas_cmp_end_7
pas_cmp_true_7:
          mov eax, 1
pas_cmp_end_7:
          push eax
          pop ecx
          pop eax
          or eax, ecx
          push eax
          pop eax
          test eax, eax
          jz pas_else_5
          push OFFSET pas_literal_30
          push 5
          call pas_print
          jmp pas_end_5
pas_else_5:
          push OFFSET pas_literal_31
          push 5
          call pas_print
pas_end_5:
          push DWORD PTR pas_literal_5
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
PUBLIC pas_start
pas_start PROC
          call pas_init
          call pas_function_3
          ret
pas_start ENDP
END
