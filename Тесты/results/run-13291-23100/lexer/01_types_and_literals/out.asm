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
pas_literal_2       SDWORD -128
pas_literal_4       SDWORD -32768
pas_literal_6       SDWORD 2147483647
pas_literal_8       BYTE 10
pas_literal_10      BYTE 1
pas_literal_12      BYTE "Готово: ""да"" \",0
pas_literal_13      BYTE 0
pas_literal_14      SDWORD 0

.code
pas_function_0:
          push ebp
          mov ebp, esp
          mov ecx, 69
pas_init_locals_0:
          push 0
          loop pas_init_locals_0
          push DWORD PTR pas_literal_2
          pop eax
          mov BYTE PTR [ebp-4], al
          push DWORD PTR pas_literal_4
          pop eax
          mov WORD PTR [ebp-8], ax
          push DWORD PTR pas_literal_6
          pop eax
          mov DWORD PTR [ebp-12], eax
          movzx eax, BYTE PTR pas_literal_8
          push eax
          pop eax
          mov BYTE PTR [ebp-16], al
          movzx eax, BYTE PTR pas_literal_10
          push eax
          pop eax
          mov BYTE PTR [ebp-20], al
          push OFFSET pas_literal_12
          lea ecx, [ebp-276]
          push ecx
          call pas_copy
          movsx eax, BYTE PTR [ebp-4]
          push eax
          push 1
          call pas_print
          movsx eax, WORD PTR [ebp-8]
          push eax
          push 2
          call pas_print
          push DWORD PTR [ebp-12]
          push 3
          call pas_print
          movzx eax, BYTE PTR [ebp-16]
          push eax
          push 4
          call pas_print
          movzx eax, BYTE PTR [ebp-20]
          push eax
          push 6
          call pas_print
          lea eax, [ebp-276]
          push eax
          push 5
          call pas_print
          movzx eax, BYTE PTR pas_literal_13
          push eax
          push 6
          call pas_print
          push DWORD PTR pas_literal_14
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
