// 어셈블리 코드 리버싱

long long decode2(long long x, long long y, long long z) {
	y -= z;
	x *= y;

	if (y & 1) { return ~x; }
	else { return x; }

	/*
	y <<= 63;
	y >>= 63;
	return x^y;
	*/
}

/*
decode2:
	subq %rdx, %rsi
	imulq %rsi, %rdi
	movq %rsi, %rax
	
	# LSB로 모든 비트를 채우는 코드로 확인된다.
	salq $63, %rax
	sarq $63, %rax
	
	# LSB = 1 : return ~x
	# LSB = 0 : return x
	xorq %rdi, %rax
	ret
*/
