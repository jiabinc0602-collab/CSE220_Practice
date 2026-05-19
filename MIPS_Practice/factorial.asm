.data
msg: .asciiz "Integer for factorial: "


.text
main:
	li $v0, 4					# print string
	la $a0, msg					# loads msg
	syscall
	
	li $v0, 5					# reads integer input
	syscall
	
	move $a1, $v0					# moves input to a1
	
	jal factorial					# calls factorial
	
	move $a0, $v0					# move answer to a0
	li $v0, 1					# print integer
	syscall

	j end

factorial:
	addi $sp, $sp, -8				# growing stack to store original return address and arg
	sw $ra, 4($sp)					# saving return address
	sw $a1, 0($sp)					# saving argument
	
	bgt $a1, 1, recursion				# if n > 1, continue recursing
	
	li $v0, 1					# if n <= 1, return 1
	
	j epilogue
	
	
	

recursion:
	addi $a1, $a1, -1				# calculates n-1 for next step
	
	jal factorial					# calls itself
	
	lw $a1, 0($sp)					# loads original n from stack
	
	mul $v0, $a1, $v0				# multiplies for factorial, n-1 * n
	
epilogue:
	lw $ra, 4($sp)					# loads original return address
	addi $sp, $sp, 8				# deallocates stack space
	
	jr $ra
	

end:
	li $v0, 10					# end program
	syscall
