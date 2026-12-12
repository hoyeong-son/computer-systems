/*
typedef struct {
	long idx; // %rdx에 idx 값을 담아뒀기 때문에 long
	long x[4];
} a_struct;
*/

typedef struct {
	int first;
	a_struct a[CNT];
	int last;
} b_struct;

void test(long i, b_struct *bp) {
	int n = bp->first + bp->last;
	a_struct *ap = &bp->a[i];
	ap->x[ap->idx] = n;

	// ((bp->a[i]).x)[(bp->a[i]).idx] = n;
	// 기계어는 위와 같이 ap 변수 없이 처리한 모습
}

// a_struct : 40byte
// CNT : 7
// CNT 값과 a_struct의 선언문 추정 문제 (a_struct는 idx와 x 뿐이며 부호형 값을 가진다 가정)
/*
0000000000000000 <test>:
    0:   8b 8e 20 01 00 00    mov    0x120(%rsi),%ecx		# 0x120(%rsi) = caller stack b.last
    6:   03 0e                add    (%rsi),%ecx		# %ecx = b.last + b.first (= n)
    8:   48 8d 04 bf          lea    (%rdi,%rdi,4),%rax		# %rax = 5i
    c:   48 8d 04 c6          lea    (%rsi,%rax,8),%rax		# %rax = &b + 40i
    10:  48 8b 50 08          mov    0x8(%rax),%rdx		# %rdx = (&b + 40i + 8) 메모리 = (bp->a[i]), a_struct : 40byte
    14:  48 63 c9             movslq %ecx,%rcx			# %rcx = b.first + b.last
    17:  48 89 4c d0 10       mov    %rcx,0x10(%rax,%rdx,8)	# 목적지 : (&b + 40i + 8) + (8idx + 8)
    1c:  c3                   retq
*/
