## 3.5.1. 유효주소 적재

- 유효주소 적재 인스트럭션 `leaq`는 `movq`의 변형이라 생각하면 된다.
- `mov` 인스트럭션은 memory operand의 주소를 역참조 후 copy
- `lea` 인스트럭션은 memory operand의 주소를 그대로 copy
- `lea`는 memory 역참조를 아예 하지 않으며 destination은 레지스터만 가능하다.

```asm
movq %rdx, %rax ; %rdx에 적재돼있는 주소를 %rax에 copy
movq 0x4(%rdx), %rax ; 역참조한 데이터를 %rax에 copy
leaq 0x4(%rdx), %rax ; %rdx + 4 메모리 주소를 그대로 %rax에 copy

; 위 leaq 연산을 movq로 다음과 같이 구현할 수 있다.
movq %rdx, %rax;
addq $0x4, %rax;
```

- `lea`는 `D(Rb,Ri,s)` 형태의 주소의 계산만 하고 메모리 역참조는 하지 않은채 그 값을 목적지 레지스터에 저장한다. 주소는 본질적으로 정수이고 주소 계산식은 정수 산술이므로, 포인터와 무관한 단순 정수 연산에도 컴파일러가 `lea`를 활용한다.

## 3.5.2. 단항 및 이항 연산

- `add`, `sub`, `mul`, `imul`, `inc`, `dec`, ...

- 궁금증 : 연산 인스트럭션은 하드웨어의 실제 동작까지 결정하는가?
	- x86 ISA에는 `imul`이 존재하지만, 이를 전용 하드웨어 곱셈기가 실행할지, 소형 곱셈기가 여러 사이클에 걸쳐 계산할지, 마이크로코드의 시프트-덧셈 루트로 처리할지는 CPU 구현에 따라 다르다. 프로그램에서는 결과가 같지만 하드웨어적인 수행은 다를 수 있다.
	- 곱셈 명령어가 없는 ISA도 존재한다. 이땐 컴파일러 혹은 작성자가 직접 시프트-덧셈으로 구현해야 한다.

## 3.5.3. 쉬프트 연산

- `sal`, `sar`, `shl`, `shr`

- 다음은 `-Og` 옵션으로 컴파일한 결과이다.
	- `imul`은 지연 시간이 약 3사이클인 반면, `leaq`와 `salq`는 각각 1사이클이라 명령어는 2개로 늘어도 총 지연이 더 짧다.
	- 단순한 곱셈 연산 한번조차 최적화를 한다는 점에 진심으로 감탄했다.
- `0x0F0F0F0F`는 최상위 비트가 0인 32비트 상수라서 64비트로 확장해도 상위 32비트가 0이다. 따라서 `t1 & 0x0F0F0F0F`의 상위 32비트는 항상 0이고, x86-64에서 32비트 레지스터에 쓰면 상위 32비트가 자동으로 0이 되므로 `andl`로도 `andq`와 같은 결과를 얻는다.
	- `andl`이 `andq`와 결과가 같은데 REX 접두 바이트가 필요없어 명령어의 바이트가 1 작기 때문에 이렇게 최적화하여 컴파일하는듯 하다.

```c
long arith(long x, long y, long z) {
        long t1 = x ^ y;
        long t2 = z * 48;
        long t3 = t1 & 0x0F0F0F0F;
        long t4 = t2 - t3;
        return t4;
}
```

```asm
arith:
        endbr64
        xorq    %rsi, %rdi
        leaq    (%rdx,%rdx,2), %rax
        salq    $4, %rax
        andl    $252645135, %edi
        subq    %rdi, %rax
        ret
```

