; Name: Aditya Kumar
; Roll Number: 2501CS19
; email: aditya_2501cs19@iitp.ac.in
; Declaration of Authorship: I, Aditya Kumar, declare that this code is my own original work.
;
; TEST DESCRIPTION: Evaluates the polynomial y = Ax^2 + Bx + C.

; ALGORITHM: Heavy use of the custom 'mul' instruction.

start:
    ; 1. Calculate x^2
    ldc x
    ldnl 0       ; A = x
    ldc x
    ldnl 0       ; B = x, A = x
    mul          ; A = x * x (x^2)
    ldc x_sq
    stnl 0

    ; 2. Calculate A * x^2
    ldc A_coeff
    ldnl 0       ; A = A
    ldc x_sq
    ldnl 0       ; B = A, A = x^2
    mul          ; A = A * x^2
    ldc term1
    stnl 0

    ; 3. Calculate B * x
    ldc B_coeff
    ldnl 0       ; A = B
    ldc x
    ldnl 0       ; B = B, A = x
    mul          ; A = B * x
    ldc term2
    stnl 0

    ; 4. Add them all together (term1 + term2 + C)
    ldc term1
    ldnl 0       ; A = term1
    ldc term2
    ldnl 0       ; B = term1, A = term2
    add          ; A = term1 + term2
    
    ldc C_coeff
    ldnl 0       ; B = term1 + term2, A = C
    add          ; A = term1 + term2 + C

    ldc result
    stnl 0
    HALT

; --- Variables ---
x:       data 5
x_sq:    data 0
A_coeff: data 2
B_coeff: data 3
C_coeff: data 4
term1:   data 0
term2:   data 0
result:  data 0