// 고차원 array 해석
#define R 7
#define S 5
#define T 13

long A[R][S][T];

long store_ele(long i, long j, long k, long *dest) {
	*dest = A[i][j][k];
	return sizeof(A);
}

/*
store_ele:
    leaq    (%rsi,%rsi,2), %rax	# %rax = 3 * j
    leaq    (%rsi,%rax,4), %rax # %rax = 13 * j
    movq    %rdi, %rsi		# %rsi = i
    salq    $6, %rsi		# %rsi = 64 * i
    addq    %rsi, %rdi		# %rdi = 65 * i
    addq    %rax, %rdi		# %rdi = 65 * i + 13 * j
    addq    %rdi, %rdx		# %rdx = 65 * i + 13 * j + k
    movq    A(,%rdx,8), %rax	# A + %rdx * 8 (8byte long)
    movq    %rax, (%rcx)	# *dest 역참조 값 저장
    movl    $3640, %eax		# sizeof(A) 컴파일러가 사전 연산한 결과 : 3640, R * S * T = 455
    ret
*/

// 1차원 array 원소 개수 : 13
// 2차원 matrix 원소 개수 : 65
	// matrix 하나당 row 개수 : 65 / 13 = 5
// 3차원 tensor 원소 개수 : 455
	// 2차원 matrix 개수 : 455 / 65 = 7

