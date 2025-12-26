; This file contains the main game loop, initialization, and game control for the game

extern printf
extern malloc
extern free
extern rand
extern strlen
extern strcpy
extern encrypt_xor
extern encrypt_caesar
extern play_game
extern srand
extern time

section .data
    intro_msg: db "===== DUNGEON CIPHER ADVENTURE =====", 10, \
                  "You awake in darkness, trapped in an ancient dungeon.", 10, \
                  "Encrypted messages surround you. Decrypt all 12 rooms to escape!", 10, \
                  "Starting stats: 4 Lives | 5 Cipher Lenses | 2 Keys", 10, 10, 0
    
    room1: db "You awake in a cold stone chamber. A faint torch flickers on the wall.", 0
    room2: db "The air smells of dust and age. Ancient runes are carved into the floor.", 0
    room3: db "A narrow corridor stretches ahead, echoes of dripping water guide your steps.", 0
    room4: db "You find a sealed door etched with symbols, it hums with strange energy.", 0
    room5: db "Inside, rusted chains hang from the ceiling. Something once lived here.", 0
    room6: db "A whisper brushes past your ear: 'Find the cipher... or remain forever'.", 0
    room7: db "You enter a library of crumbling tomes. One book glows faintly with power.", 0
    room8: db "A puzzle stands before you, caesaring tiles that seem to rearrange themselves.", 0
    room9: db "The walls pulse with light. You sense you're being watched by unseen eyes.", 0
    room10: db "At the dungeon's heart, you uncover an iron key carved with your name.", 0
    room11: db "A hidden passage opens. You glimpse sunlight bleeding through the cracks.", 0
    room12: db "You step into the light. The dungeon fades, you have broken the cipher and escaped.", 0
    
    room_ptrs: dq room1, room2, room3, room4, room5, room6, room7, room8, room9, room10, room11, room12
    
    fmt_str: db "%s", 0

section .bss
    room_array: resq 12
    room_plaintext: resq 12
    room_encrypted: resb 12
    room_cipher_type: resb 12
    room_length: resq 12

section .text
    global main
    global room_array
    global room_plaintext
    global room_encrypted
    global room_cipher_type
    global room_length

; init all 12 rooms with encrypted messages
init_rooms:
    push rbp
    mov rbp, rsp
    sub rsp, 32
    
    xor r12, r12
    
.init_loop:
    cmp r12, 12
    jge .init_done
    
    lea rax, [rel room_ptrs]
    mov rdi, [rax + r12 * 8]
    
    xor rcx, rcx
.strlen_loop:
    cmp byte [rdi + rcx], 0
    je .strlen_done
    inc rcx
    jmp .strlen_loop
    
.strlen_done:
    mov r13, rcx
    
    mov rdi, r13
    add rdi, 1
    call malloc
    mov r14, rax
    
    lea rax, [rel room_ptrs]
    mov rsi, [rax + r12 * 8]
    mov rdi, r14
    
    xor rcx, rcx
.copy_loop:
    cmp byte [rsi + rcx], 0
    je .copy_done
    mov al, [rsi + rcx]
    mov [rdi + rcx], al
    inc rcx
    jmp .copy_loop
    
.copy_done:
    mov byte [rdi + rcx], 0
    
    mov rdi, r13
    add rdi, 1
    call malloc
    mov r15, rax
    
    lea rax, [rel room_ptrs]
    mov rsi, [rax + r12 * 8]
    mov rdi, r15
    
    xor rcx, rcx
.copy_plaintext_loop:
    cmp byte [rsi + rcx], 0
    je .copy_plaintext_done
    mov al, [rsi + rcx]
    mov [rdi + rcx], al
    inc rcx
    jmp .copy_plaintext_loop
    
.copy_plaintext_done:
    mov byte [rdi + rcx], 0
    
    mov [rel room_plaintext + r12 * 8], r15
    
    call rand
    mov rcx, 2
    xor edx, edx
    div rcx
    mov byte [rel room_cipher_type + r12], dl
    
    mov rdi, r14
    mov rsi, r13
    cmp byte [rel room_cipher_type + r12], 0
    ; encryption
    je .use_xor
    call encrypt_caesar
    jmp .cipher_done
    
.use_xor:
    call encrypt_xor
    
.cipher_done:
    mov byte [rel room_encrypted + r12], 1
    
    mov [rel room_length + r12 * 8], r13
    
    mov [rel room_array + r12 * 8], r14
    
    inc r12
    jmp .init_loop
    
.init_done:
    mov rsp, rbp
    pop rbp
    ret

; ========MAIN IS HERE==========
main:
    push rbp
    mov rbp, rsp
    sub rsp, 32
    
    lea rdi, [rel intro_msg]
    lea rax, [rel fmt_str]
    mov rsi, rdi
    mov rdi, rax
    xor rax, rax
    call printf
    
    mov rdi, 0
    call time
    mov rdi, rax
    call srand
    
    call init_rooms
    
    call play_game
    
    xor rax, rax
    mov rsp, rbp
    pop rbp
    ret
