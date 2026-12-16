ShowBill proc
    mov dx, offset name_msg
    call PrintMessage
    call PrintCarName

    mov dx, offset renter_msg
    call PrintMessage
    mov dl, renter[si]
    add dl, 30h
    call PrintCharacter

    mov dx, offset daily_msg
    call PrintMessage
    mov al, rates[si]
    call PrintMoney

    mov dx, offset duration_msg
    call PrintMessage
    mov dl, days[si]
    add dl, 30h
    call PrintCharacter

    mov dx, offset total_msg
    call PrintMessage

    ; add the daily rate once for each rental day
    mov ch, 0
    mov cl, days[si]
    mov al, 0
calculate_rent:
    add al, rates[si]
    loop calculate_rent

    call PrintMoney
    ret
ShowBill endp
