// 구조체 padding 분석
// 구조체 멤버의 시작 오프셋은 x86-64 Linux 기준 자기 크기의 배수로 한다.

#define A /* 상수 */
#define B /* 상수 */

typedef struct {
	int x[A][B];	// A * B * 4 byte
	long y;		// 8 byte
} str1;

typedef struct {
	char array[B];	// B byte
	int t;		// 4 byte
	short s[A];	// 2 * A byte
	long u;		// 8 byte
} str2;

void setVal(str1 *p, str2 *q) {
	long v1 = q->t;
	long v2 = q->u;
	p->y = v1+v2;
}

/*
setVal:
    movslq  8(%rsi), %rax	# 4 < B <= 8
    addq    32(%rsi), %rax	# 24 < 12 + 2A <= 32 -> 6 < A <= 10
    movq    %rax, 184(%rdi)	# 176 < 4AB <= 184 -> 44 < AB <= 46
    ret
*/

// 결론 : B = 5, A = 9 가 유일하게 가능함.
