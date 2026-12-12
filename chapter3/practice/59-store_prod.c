#include <stdint.h>

typedef __int128 int128_t;

void store_prod(int129_t *dest, int64_t x, int64_t y) {
	*dest = x * (int128_t) y;
} 

/* 비트 확장 후 연산의 원리는 수식 참고
store_prod:
	movq %rdx, %rax		# %rax = y_l (y의 하위 64비트)
	cqto			# %rdx:%rax = y를 128비트로 부호 확장 -> %rdx = y_h (0 or -1)
	movq %rsi, %rcx		# %rcx = x
	sarq $63, %rcx		# %rcx = x_h
	imulq %rax, %rcx	# %rcx = x_h * y_l
	imulq %rsi, %rdx	# %rdx = x_l * y_h
	addq %rdx, %rcx		# %rcx = (x_h * y_l) + (x_l * y_h)
	mulq %rsi		# unsigned 곱셈, %rdx:%rax = x_l * y_l (128비트 결과)
	addq %rcx, %rdx		
	movq %rax, (%rdi)
	movq %rdx, 8(%rdi)
	ret
*/
