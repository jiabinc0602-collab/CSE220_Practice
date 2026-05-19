.data
# node: .word [data], [address of next node]
node1: .word 5, node2    # Data = 5, Next = node2
node2: .word 10, node3   # Data = 10, Next = node3
node3: .word 15, 0       # Data = 15, Next = 0 (NULL terminator)


.text
main:
	la $a0, node1							# loads linkedlist
	jal listLength							# calls list length function
	
	move $a0, $v0							# moves return value to $a0
	li $v0, 1							# print integer
	syscall
	
	li $v0, 10							# end program
	syscall
	
listLength:
	addi $sp, $sp, -8						# extending stack pointer downwards
	
	sw $ra, 4($sp)							# saves return address
	sw $a0, 0($sp)							# saves linkedlist node
	
	li $v0, 0							# default return is 0
	beq $a0, $zero, end_recursion					# if head == null, end recursion
	
	lw $a0, 4($a0)							# loads next pointer
	jal listLength							# recursive call
	
	lw $a0, 0($sp)							# loads original n value
	addi $v0, $v0, 1						# $v0 = 1 + listlength(n-1)			
	
end_recursion:
	lw $ra, 4($sp)							# loads original return address
	addi $sp, $sp, 8						# restores stack space
	jr $ra								# return