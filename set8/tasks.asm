global calc_area
global is_odd
global range_sum
global squared_sum
global analyze_rectangle
global count_steps
global digit_count
global array_even_count
global array_min_value
global array_is_sorted
global convert_array
global array_distinct_count
global count_letters
global count_words
global is_palindrome
global check_anagrams
global valid_student_number

section .text
calc_area:
    mov rax, rdi
    imul rax, rsi
    ret

is_odd:
    and rdi, 1
    mov rax, rdi
    ret

range_sum:
    mov rax, 0
    mov rcx, 1
rs_loop_start:
    add rax, rcx
    inc rcx
    cmp rcx, rdi
    jle rs_loop_start
    ret

squared_sum:
    mov rax, 0
    mov rdx, 1
    mov rcx, 1
ss_loop_start:
    mov rdx, rcx
    imul rdx, rdx
    add rax, rdx
    inc rcx
    cmp rcx, rdi
    jle ss_loop_start;
    ret

analyze_rectangle:
    mov rax, rdi
    imul rax, rsi

    mov [rdx], rax

    mov rax, rdi
    add rax, rsi
    imul rax, 2

    mov [rcx], rax
    ret

count_steps:
    mov rax, rdi    ;res
    mov rdx, 0      ;inc

cs_loop_start:
    cmp rax, 0
    je cs_return
    
    inc rdx

    test rax, 1
    jz cs_even

    dec rax
    jmp cs_loop_start
cs_even:
    sar rax, 1
    jmp cs_loop_start
cs_return:
    mov rax, rdx
    ret

digit_count:
    mov r8, 0
    mov rcx, 10
    mov rax, rdi
dc_loop_start:
    cqo
    idiv rcx
    inc r8
    cmp rax, 0
    jnz dc_loop_start
    mov rax, r8
    ret

array_even_count:
    mov rdx, rsi            ;arr count
    mov r8, 0               ;pointer
    mov rax, 0              ;res
aec_loop:
    cmp rdx, 0
    je aec_ret
    dec rdx
    mov rcx, [rdi + r8]     ;get current value
    add r8, 4
    and rcx, 1              ;is odd
    jnz aec_loop
    inc rax
    jmp aec_loop
aec_ret:
    ret

array_min_value:
    mov eax, [rdi]          ;first value
    mov rdx, rsi            ;arr count
    dec rdx
    mov r8, 4               ;pointer
amv_loop:
    cmp rdx, 0
    je amv_ret
    dec rdx
    mov ecx, [rdi + r8]
    add r8, 4
    cmp eax, ecx
    jl amv_loop
    mov eax, ecx
    jmp amv_loop
amv_ret:
    ret

array_is_sorted:
    mov eax, 1              ;result
    mov ecx, [rdi]          ;first value
    mov rdx, rsi            ;arr count
    dec rdx
    mov r8, 4               ;pointer
ais_loop:
    cmp rdx, 0
    je ais_ret
    dec rdx

    mov r9d, [rdi + r8]
    add r8, 4

    cmp ecx, r9d            ;is less
    mov ecx, r9d
    jle ais_loop

    mov eax, 0
    jmp ais_ret
ais_ret:
    ret

convert_array:
    mov rdx, rsi            ;arr count
    mov r8, -4              ;pointer
ca_loop:
    add r8, 4
    cmp rdx, 0
    je ca_ret
    dec rdx

    mov eax, [rdi + r8]     
    cmp eax, 0
    jge ca_loop             ;jump if a >= 0

    neg eax
    mov [rdi + r8], eax
    jmp ca_loop   
ca_ret:
    ret

array_distinct_count:
    mov ecx, [rdi]          ;first element
    mov rdx, rsi            ;arr count
    mov eax, 0              ;result
    mov r8, 0               ;1st ptr offset
    mov r9, 0               ;2nd ptr offset

adc_loop:
    cmp rdx, 0
    je adc_ret
    dec rdx

    mov ecx, [rdi + r8]
    mov r9, r8
    add r8, 4
    jmp adc_check_vals

adc_inc_dist:
    inc eax
    jmp adc_loop

adc_check_vals:
    cmp r9, 0
    je adc_inc_dist
    
    sub r9, 4
    cmp ecx, [rdi + r9]
    jne adc_check_vals
    jmp adc_loop

adc_ret:
    ret

count_letters:
    mov dl, sil     ;char
    mov rax, 0      ;count
    mov r8, 0       ;offset
cl_loop:
    mov cl, [rdi + r8]
    inc r8

    cmp cl, 0
    je cl_ret

    cmp cl, dl
    jne cl_loop

    inc rax
    jmp cl_loop
cl_ret:
    ret

count_words:
    mov rax, 0          ;result
    mov r8, 0           ;offset
cw_loop:
    mov cl, [rdi + r8]
    inc r8

    cmp cl, 0
    je cw_ret
    
    cmp cl, ' '
    jne cw_inc

    inc rax
    jmp cw_loop
cw_inc:
    jmp cw_loop
cw_ret:
    inc rax
    ret

is_palindrome:
    mov rax, 0          ;result
    mov r8, 0           ;offset 1
    mov r9, 0           ;offset 2
ip_len:
    mov cl, [rdi + r9]
    inc r9

    cmp cl, 0
    jne ip_len
    
    sub r9, 2
ip_loop:
    mov cl, [rdi + r8]
    mov dl, [rdi + r9]
    
    inc r8
    dec r9
    
    cmp cl, dl
    jne ip_ret
    
    cmp r8, r9
    jle ip_loop

    mov rax, 1
ip_ret:
    ret

check_anagrams:
    mov rax, 0          ;res
    sub rsp, 256 * 4    ;array for all chars
    mov r8, 0           ;offset

can_init_arr:
    mov dword [rsp + r8 * 4], 0
    inc r8

    cmp r8, 256
    jl can_init_arr

    mov r8, 0

can_count_chars:
    mov cl, [rdi + r8]
    mov dl, [rsi + r8]
    inc r8

    cmp cl, 0
    je can_check_null_term

    cmp dl, 0
    je can_check_null_term

    movzx ecx, cl
    movzx edx, dl

    inc dword [rsp + rcx * 4]
    dec dword [rsp + rdx * 4]

    jmp can_count_chars

can_check_null_term:
    cmp cl, dl
    jne can_ret

    mov r8, 0

can_check_arr:
    cmp dword [rsp + r8 * 4], 0
    jne can_ret

    inc r8
    cmp r8, 256
    jl can_check_arr

    mov rax, 1

can_ret:
    add rsp, 1024
    ret

;Checks a University of Helsinki student number
;  - The number consists of nine digits 0-9 and the first digit is 0
;  - The last digit is a checksum calculated from other digits
;  - The checksum is calculated as a sum using the weights {3,7,1,3,7,1,3,7}
;  - If the result is divisible by 10, the checksum is 0
;  - Otherwise the checksum is the distance to the next multiple of ten
;Example: consider 012749139
;  - The format of the number is correct (nine digits, first digit 0)
;  - Let's calculate the checksum: 3*0+7*1+1*2+3*7+7*4+1*9+3*1+7*3 = 91
;  - The distance to the next multiple of ten is 9
;  - The checksum matches the last digit, so the number is valid

valid_student_number:
    xor rax, rax
    mov r8, 0               ;offset
    mov r9, 9               ;len
    mov r10d, 0             ;checksum

    sub rsp, 8 * 4          ;weights

    mov dword [rsp],        3
    mov dword [rsp + 4],    7
    mov dword [rsp + 8],    1
    mov dword [rsp + 12],   3
    mov dword [rsp + 16],   7
    mov dword [rsp + 20],   1
    mov dword [rsp + 24],   3
    mov dword [rsp + 28],   7

    mov cl, [rdi]           ;check first
    cmp cl, '0'
    jne vsn_ret

vsn_loop:
    mov cl, [rdi + r8]

    cmp cl, 0               
    je vsn_validate

    cmp cl, '0'             ;c < '0'
    jl vsn_ret

    cmp cl, '9'             ;c > '9'
    jg vsn_ret

    cmp r8, 9               ;len > 9
    jg vsn_ret

    cmp r8, 7
    jg _vsn_checksum_end

    movzx ecx, cl           ;add to checksum
    sub ecx, '0'
    imul ecx, dword [rsp + r8 * 4] 
    add r10d, ecx
    
    _vsn_checksum_end

    inc r8

    jmp vsn_loop

vsn_validate:
    cmp r8, 9
    jne vsn_ret

    mov r12d, [rdi + 8]     ;last digit
    sub r12d, '0'

    mov eax, r10d           ;checksum modulo
    cdq
    mov ecx, 10
    idiv ecx

    mov r10d, edx

    xor rax, rax

    cmp r10d, 0             ;first comparison
    jne vsn_modulo_nz
    cmp r10d, r12d
    jne vsn_modulo_nz
    mov rax, 1
    jmp vsn_ret

vsn_modulo_nz:
    mov r11d, 10            ;second comparison
    sub r11d, r10d
    cmp r12d, r11d
    jne vsn_ret
    mov rax, 1

vsn_ret:
    add rsp, 8 * 4
    ret
