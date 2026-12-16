.model small
.stack 100h

.data
    account db 0               ; 1 and 2 are users, 3 is the admin
    choice db ?
    user1_pin db "1234"
    user2_pin db "5678"
    admin_pin db "2468"
    typed_pin db 4 dup(?)

    ; the same index refers to the same car in all four arrays
    rates db 2, 3, 4, 5        ; daily rate in thousands of rupees
    days db 4 dup(0)
    renter db 4 dup(0)         ; 0 = available, 1 or 2 = user id
    pending db 4 dup(0)        ; 1 = waiting for the admin

    include data\text.inc

.code
main proc
    mov ax, 0003h              ; 80-column text mode
    int 10h
    mov ax, @data
    mov ds, ax

login_screen:
    call login
    cmp account, 0
    je close_program
    cmp account, 3
    je open_admin

    call user_menu
    jmp login_screen

open_admin:
    call admin_menu
    jmp login_screen

close_program:
    mov dx, offset bye_msg
    call print_msg
    mov ax, 4c00h
    int 21h
main endp

include utils\io.inc
include modules\login.inc
include modules\cars.inc
include modules\user.inc
include modules\admin.inc
include modules\bill.inc

end main
