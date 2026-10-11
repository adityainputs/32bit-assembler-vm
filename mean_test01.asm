; Name: Aditya Kumar
; Roll Number: 2501CS19
; email: aditya_2501cs19@iitp.ac.in
; Declaration of Authorship: I, Aditya Kumar, declare that this code is my own original work.
;
; TEST DESCRIPTION: Calculates the mean of a 4-element array.

; ALGORITHM: Sums elements using a loop, then tests the 'div' instruction.

start:
    ldc 0
    ldc sum
    stnl 0       ; Initialize sum = 0

    ldc 0
    ldc i
    stnl 0       ; Initialize loop counter i = 0

loop:
    ldc 4        ; n = 4
    ldc i
    ldnl 0       
    sub          ; A = 4 - i
    brz done     ; If (4 - i) == 0, we reached the end of the array
    
    ; Load array[i]
    ldc array
    ldc i
    ldnl 0
    add          
    ldnl 0       ; A = value of array[i]
    
    ; Add to sum
    ldc sum
    ldnl 0       ; B = array[i], A = current sum
    add          ; A = sum + array[i]
    ldc sum
    stnl 0       ; Update sum in memory
    
    ; Increment i (i++)
    ldc i
    ldnl 0
    adc 1
    ldc i
    stnl 0
    br loop

done:
    ; Calculate mean = sum / 4
    ldc sum
    ldnl 0       ; A = sum (100)
    ldc 4        ; B = sum (100), A = 4
    div          ; A = B / A = 100 / 4 = 25
    ldc mean
    stnl 0
    HALT

; --- Variables ---
sum:    data 0
i:      data 0
mean:   data 0
array:  data 10
        data 20
        data 30
        data 40