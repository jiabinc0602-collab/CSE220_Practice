.data
arr: .word 5,10,15,20,25
length: .word 5

.text
main:
	la $a0, arr					# Loads array from data
	lw $a1, length					# Loads length from data
	
	jal sum_array
	
	move $a0, $v0					# moves sum to $a0 to print
	li $v0, 1					# print integer
	syscall
	
	j exit						# exit program

sum_array:
	li $t0, 0					# loads i = 0 to keep track of index
	li $t1, 0					# loads sum = 0 to keep track of sum
	
	loop:
		bge $t0, $a1, end_loop				# if i >= length, end loop
		
		lw $t2, 0($a0)					# loads value from array
		add $t1, $t1, $t2				# adds value to sum
		
		addi $a0, $a0, 4				# moves array pointer to next index
		addi $t0, $a0, 1				# increments i pointer
		
		j loop
		
	end_loop:
		move $v0, $t1					# moves sum to return
		jr $ra
		
		

exit:
	li $v0, 10					# end progrma
	syscall
	