// 프로시저 간 구조체의 전달 해석 (stack 활용 방식)

typedef struct {
	long a[2];	// 16byte
	long *p;	// 8byte
} strA;

typedef struct {
	long u[2];
	long q;
} strB;

strB process(strA s) {
	strB r;
	r.u[0] = s.a[1];
	r.u[1] = s.a[0];
	r.q = *s.p;
	return r;
}

long eval(long x, long y, long z) {
	strA s;
	s.a[0] = x;
	s.a[1] = y;
	s.p = &z;
	strB r = process(s);
	return r.u[0] + r.u[1] + r.q;
}

/*
process:			# 8~31(%rsp) = s (호출자의 스택으로 인자 전달)
    movq    %rdi, %rax		# %rax = %rdi : 반환값 저장할 주소 (hidden 포인터 반환 규약)
    movq    24(%rsp), %rdx	# %rdx = s.p
    movq    (%rdx), %rdx	# %rdx = *s.p (= z)
    movq    16(%rsp), %rcx	# %rcx = s.a[1]
    movq    %rcx, (%rdi)	# r.u[0] = s.a[1]
    movq    8(%rsp), %rcx	# %rcx = s.a[0]
    movq    %rcx, 8(%rdi)	# r.u[1] = s.a[0]
    movq    %rdx, 16(%rdi)	# r.q = *s.p
    ret				# 반환값은 무의미, %rsp 8 증가


eval:
    subq    $104, %rsp		# stack frame 104byte 확보 (call 시점 16바이트 정렬)
    movq    %rdx, 24(%rsp)	# z를 스택에 저장 : 24~31(%rsp)
    leaq    24(%rsp), %rax	# %rax = &z
				
				# s 메모리 범위 : 0~23(%rsp)
    movq    %rdi, (%rsp)	# s.a[0] = x
    movq    %rsi, 8(%rsp)	# s.a[1] = y
    movq    %rax, 16(%rsp)	# s.p = &z

    leaq    64(%rsp), %rdi	# %rdi = &r (반환값을 호출자의 stack에 직접 기록하는 방식)
    call    process		# %rsp 8 감소

				# return 값 연산
    movq    72(%rsp), %rax	# %rax = r.u[1]
    addq    64(%rsp), %rax	# %rax += r.u[0]
    addq    80(%rsp), %rax	# %rax += r.q

    addq    $104, %rsp		# stack frame 해제
    ret
*/
