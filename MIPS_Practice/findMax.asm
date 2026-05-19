.data 
arr: .word 10, 20, 55, 100, 92
length: .word 5

.text

main:
	la $a1, arr				# Loads array from data
	lw $a2, length				# Loads length from data
	
	jal findMax				# Calls findMax
	
	move $a0, $v0				# Takes int max and stores on $a0 to print
	li $v0, 1				# Print integer
	syscall
	
	j end

findMax:
	li $t0, 0				# Loads i = 0 to traverse loop
	
	li $t1, 0				# int max = 0
	
	loop:
		bge $t0, $a2, endLoop		# If i >= length of array, we end loop
		
		lw $t2, 0($a1)			# Loads value from array
		
		ble $t2, $t1, inc		# If value is not greater, we skip
		
		move $t1, $t2			# copies higher value to max
		
		inc:
			addi $a1, $a1, 4		# Incrememnt pointer by 4 bytes
			addi $t0, $t0, 1		# Increment i by 1
		
			j loop
	
	endLoop:
		move $v0, $t1			# moves max to v0
		jr $ra				# Returns to main
		

end:
	li $v0, 10				# end program
	syscall