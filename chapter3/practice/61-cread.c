// cread와 같은 동작을 하지만 조건부 이동을 사용하는 cread_alt를 작성

long cread(long *xp) {
	// null 포인터 역참조 위험 때문에 cmov를 사용할 수 없음
	return (xp ? *xp : 0);
}

/*
cread:
	movq	(%rdi), %rax	# xp가 null이어도 메모리 역참조가 필요
	testq   %rdi, %rdi
	movl    $0, %edx
	cmove   %rdx, %rax
	ret
*/

long cread_alt(long *xp) {
	// 메모리 주소 자체를 저장 이동, 역참조는 마지막 안전한 (%rax)만 읽게 됨
	long zero = 0;
	long *p = (xp ? xp : &zero);
	return *p;
}
