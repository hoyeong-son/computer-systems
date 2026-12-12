// 1 <= n <= 63 일때만 정상적으로 동작하는 코드
long loop(long x, long n) {
	long result = 0;
	long mask;
	for (mask = 1; mask != 0; mask <<= n) {
		result |= (x & mask);
	}
	return result;
}

// A. %rdi: x, %rsi: y, %rax: result, %rdx: mask

/*
loop:
	movl %esi, %ecx # 이후 n을 shift로 사용하기에 하위 8비트(63까지)만 의미가 있다. (상위 32비트 절삭한 모습)
	movl $1, %edx	# mask = 1
	movl $0, %eax	# result = 0
	jmp .L2
    .L3:
	movq %rdi, %r8
	andq %rdx, %r8	# x & mask
	orq %r8, %rax	# result |= (x & mask)
	salq %cl, %rdx	# mask <<= n
    .L2:
	testq %rdx, %rdx
	jne .L3		# mask != 0
*/
