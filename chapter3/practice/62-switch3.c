// 정수 상수에 이름을 붙이는 문법 0, 1, 2, ...
typedef enum {MODE_A, MODE_B, MODE_C, MODE_D, MODE_E} mode_t;

long switch3(long *p1, long *p2, mode_t action) {
	long result = 0;
	switch(action) {
		case MODE_A:
			result = *p2;
			*p2 = *p1;
			break;
		case MODE_B:
			result = *p1;
			result += *p2;
			*p1 = result;
			break;
		case MODE_C:
			*p1 = 59;
			result = *p2;
			break;
		case MODE_D:
			*p1 = *p2;
			result = 27;
			break;
		case MODE_E:
			result = 27;
			break;
		default:
			result = 12;
			break;
	}

	return result;
}

/*
.L8: // MODE_E
    movl $27, %eax
    ret

.L3: // MODE_A
    movq (%rsi), %rax    // %rax에 *p2 값 저장
    movq (%rdi), %rdx    // %rdx에 *p1 값 저장
    movq %rdx, (%rsi)    // *p2 = *p1
    ret

.L5: // MODE_B
    movq (%rdi), %rax    // %rax에 *p1 값 저장
    addq (%rsi), %rax    // %rax에 *p2 값 더함
    movq %rax, (%rdi)    // *p1 = result
    ret

.L6: // MODE_C
    movq $59, (%rdi)     // *p1 = 59
    movq (%rsi), %rax    // %rax에 *p2 값 저장
    ret

.L7: // MODE_D
    movq (%rsi), %rax    // %rax에 *p2 값 저장
    movq %rax, (%rdi)    // *p1에 *p2 값 저장
    movl $27, %eax       // result = 27
    ret

.L9: // default
    movl $12, %eax       // return 12
    ret
*/
