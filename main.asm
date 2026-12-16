.model small
.stack 100h

max_cars equ 9
name_width equ 15

.data
    account db 0               ; 1 and 2 are users, 3 is the admin
    choice db ?
    user1_id db "101$"
    user2_id db "102$"
    admin_id db "901$"
    user1_pin db "1234"
    user2_pin db "5678"
    admin_pin db "2468"
    typed_code db 4 dup(0)
    failed_pin_attempts db 3 dup(0)
    max_pin_attempts db 5

    ; the same index refers to the same car in all four arrays
    car_count db 4
    rates db 2, 3, 4, 5, 5 dup(0)   ; daily rate in thousands of rupees
    days db max_cars dup(0)
    renter db max_cars dup(0)       ; 0 = available, 1 or 2 = user account
    pending db max_cars dup(0)      ; 1 = waiting for the admin

    include data\text.inc

.code
main proc
    mov ax, @data
    mov ds, ax

login_screen:
    call Login
    cmp account, 0
    je close_program
    cmp account, 3
    je open_admin

    call ShowUserMenu
    jmp login_screen

open_admin:
    call ShowAdminMenu
    jmp login_screen

close_program:
    mov dx, offset bye_msg
    call PrintMessage
    mov al, 0
    mov ah, 4ch
    int 21h
main endp

include utils\io.inc
include modules\login.inc
include modules\cars.inc
include modules\user.inc
include modules\admin.inc
include modules\bill.inc

end main
