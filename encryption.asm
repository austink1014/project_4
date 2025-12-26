; This file implements XOR and Caesar cipher encryption/decryption functions for the game

section .text
    global encrypt_xor
    global encrypt_caesar
    global decrypt_xor
    global decrypt_caesar

; just XOR every byte with the key
encrypt_xor:
    push rbp
    mov rbp, rsp
    xor r10, r10
    mov r8d, esi

.xor_loop:
    movzx eax, byte [rdi + r10]
    test al, al
    jz .xor_done
    
    xor al, r8b
    mov byte [rdi + r10], al
    
    inc r10
    jmp .xor_loop
    
.xor_done:
    pop rbp
    ret

; shift letters by key amount and wraps around the alphabet
encrypt_caesar:
    push rbp
    mov rbp, rsp
    xor r10, r10
    mov r8d, esi
    mov r9d, 26
    xor edx, edx
    mov eax, r8d
    div r9d
    mov r8d, edx

.caesar_loop:
    movzx eax, byte [rdi + r10]
    test al, al
    jz .caesar_done
    
    cmp al, 'A'
    jl .check_caesar_lower
    cmp al, 'Z'
    jg .check_caesar_lower
    
    sub al, 'A'
    movzx eax, al
    add eax, r8d
    mov r9d, 26
    xor edx, edx
    div r9d
    mov al, dl
    add al, 'A'
    mov byte [rdi + r10], al
    jmp .caesar_next
    
.check_caesar_lower:
    cmp al, 'a'
    jl .caesar_next
    cmp al, 'z'
    jg .caesar_next
    
    sub al, 'a'
    movzx eax, al
    add eax, r8d
    mov r9d, 26
    xor edx, edx
    div r9d
    mov al, dl
    add al, 'a'
    mov byte [rdi + r10], al
    
.caesar_next:
    inc r10
    jmp .caesar_loop
    
.caesar_done:
    pop rbp
    ret

; XOR decrypt is the same as encrypt (symmetric cipher)
decrypt_xor:
    jmp encrypt_xor

; shift letters backwards by the right amount to reverse the Caesar cipher
decrypt_caesar:
    push rbp
    mov rbp, rsp
    xor r10, r10
    mov r8d, esi
    mov r9d, 26
    xor edx, edx
    mov eax, r8d
    div r9d
    mov r8d, edx
    mov eax, r8d
    neg rax
    add rax, 26
    mov r8d, eax

.decrypt_caesar_loop:
    movzx eax, byte [rdi + r10]
    test al, al
    jz .decrypt_caesar_done
    
    cmp al, 'A'
    jl .check_decrypt_lower
    cmp al, 'Z'
    jg .check_decrypt_lower
    
    sub al, 'A'
    movzx eax, al
    add eax, r8d
    mov r9d, 26
    xor edx, edx
    div r9d
    mov al, dl
    add al, 'A'
    mov byte [rdi + r10], al
    jmp .decrypt_caesar_next
    
.check_decrypt_lower:
    cmp al, 'a'
    jl .decrypt_caesar_next
    cmp al, 'z'
    jg .decrypt_caesar_next
    
    sub al, 'a'
    movzx eax, al
    add eax, r8d
    mov r9d, 26
    xor edx, edx
    div r9d
    mov al, dl
    add al, 'a'
    mov byte [rdi + r10], al
    
.decrypt_caesar_next:
    inc r10
    jmp .decrypt_caesar_loop
    
.decrypt_caesar_done:
    pop rbp
    ret
