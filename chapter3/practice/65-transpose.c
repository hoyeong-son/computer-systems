// array 크기 구하기 및 레지스터 분석

#define M 15

void transpose(long A[M][M]) {
	long i, j;
	for (i = 0; i < M; i++) {
		for (j = 0; j < i; j++) {
			long t = A[i][j];
			A[i][j] = A[j][i];
			A[j][i] = t;
		}
	}
}

/* -O2 최적화 옵션 결과 (내부 loop)
.L6:
				# swap
    movq    (%rdx), %rcx	# %rdx 메모리에 들어있는 값 -> %rcx
    movq    (%rax), %rsi	# %rax 메모리에 들어있는 값 -> %rsi
    movq    %rsi, (%rdx)	# %rsi -> %rdx 메모리
    movq    %rcx, (%rax)	# %rcx -> %rax 메모리

				# 주소 update
    addq    $8, %rdx		# %rdx 메모리 주소 8 증가 (array의 다음 원소 위치) : %rdx = &A[i][j]
    addq    $120, %rax		# %rax 메모리 주소 120 증가 (15byte) : %rax = &A[j][i], M = 15임이 여기서 드러난다.
    cmpq    %rdi, %rax		# &A[j][i] - &A[i][j]
    jne     .L6			# %rax != %rax -> loop 반복, j < i 조건으로 해석 가능.
*/

// 컴파일러가 변수 i, j를 없애고 포인터 증가로 대체한 모습.
