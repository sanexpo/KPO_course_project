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
pas_literal_2       SDWORD -2147483648
pas_literal_3       SDWORD 8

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
          mov DWORD PTR [ebp-4], eax
          push DWORD PTR pas_literal_3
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
PUBLIC pas_start
pas_start PROC
          call pas_init
          call pas_function_0
          ret
pas_start ENDP
END
