.data
arr: .word 5,10,15,20,25
size: .word 5


.text
main:
	la $a0, arr							# loads array
	lw $a1, size							# loads length of array
	
	jal sum_even							# calls sum_even
	
	move $a0, $v0							# moves sum to a0 to print
	li $v0, 1							# print integer
	syscall
	
	li $v0, 10							# end program
	syscall

sum_even:
	li $t0, 1							# loads i = 1 to traverse array
	li $t1, 0 							# sum = 0
	
	loop:
		bge $t0, $a1, end_loop					# if i >= size, end loop
		
		lw $t3, 0($a0)						# loads value from array
		add $t1, $t1, $t3					# adds value to sum
		
		addi $a0, $a0, 8					# increments by 2 indices
		addi $t0, $t0, 2					# increments i by 2
		
		j loop
	
	
	end_loop:
		move $v0, $t1						# move sum to v0
		jr $ra							# returns
	
	