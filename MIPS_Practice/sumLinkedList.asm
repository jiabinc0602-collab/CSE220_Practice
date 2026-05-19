.data
# node: .word [data], [address of next node]
node1: .word 5, node2    # Data = 5, Next = node2
node2: .word 10, node3   # Data = 10, Next = node3
node3: .word 15, 0       # Data = 15, Next = 0 (NULL terminator)


.text

main:
	la $a0, node1						# loads linkedlist
	
	jal sum_list
	
	move $a0, $v0						# moves sum to $a0 to print
	li $v0, 1						# print int
	syscall
	
	li $v0, 10						# end program
	syscall
	

sum_list:
	li $t0, 0						#sum
	loop:
		beq $a0, $zero, end_loop			# if current pointer is null, end loop
		
		lw $t1, 0($a0)					# loads data of node
		add $t0, $t0, $t1				# adds data of node to sum
		
		lw $a0, 4($a0)					# moves pointer
		
		j loop
		
	end_loop:
		move $v0, $t0					# moves sum to $a0 to print
		jr $ra						# return


