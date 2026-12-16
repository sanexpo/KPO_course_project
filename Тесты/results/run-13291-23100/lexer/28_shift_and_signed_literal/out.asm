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
pas_literal_1       SDWORD 8
pas_literal_2       SDWORD -1

.code
pas_function_0:
          push ebp
          mov ebp, esp
          push DWORD PTR pas_literal_1
          push DWORD PTR pas_literal_2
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
          push DWORD PTR pas_literal_2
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
