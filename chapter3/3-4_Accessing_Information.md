## 3.4.1. Operand Speicifier

- 대부분의 instruction은 하나 이상의 operand를 가진다.
- 오퍼랜드는 연산을 수행할 source 값과 결과를 저장할 destination 위치를 명시한다.

- operand의 분류(데이터의 위치에 따른)
	- Immediate (즉시값, 상수)
	- Register
	- Memory

- x86(AT&T) 문법에서 즉시값은 `$`를 식별자로 가진다.
- x86(Intel) 문법에서는 메모리 주소를 나타낼 때 대괄호를 사용하고, 즉시값은 식별자 없이 그대로 사용한다.

- 레지스터는 `%`를 식별자로 가진다.
	- e.g. `%rax` : 64비트 범용 레지스터

- 메모리 접근 (AT&T 기준)
	- 직접 주소 지정 : `0x1000`
	- 간접 주소 지정 : (%rax) ; %rax에 저장된 주소로 찾아가는 방식, 포인터 방식
	- 변위 주소 지정 : 8(%rax) ; %rax에 저장된 주소 + 8번지 접근
	- 인덱스 접근(배열 접근) : (%rax, %rcx, 4) ; x86-64 기준 scale : 1, 2, 4, 8만 가능

---

## 3.4.2. Data Movement Instructions

- `mov` : 출발지(Source)의 데이터 혹은 즉시값을 목적지(Destination)로 복사

- x86을 비롯한 현대 CPU 명령어 설계의 대원칙
	- 하나의 인스트럭션에서는 메모리 오퍼랜드를 하나로 제한하고, 특수 명령어만 예외로 둔다.
	- 직관적인 이유 : 메모리 접근이 CPU 연산에 비해 훨씬 느리고, 명령어는 데이터가 도착할 때까지 기다려야 하기 때문이다.
	- 주소 처리 비용, 예외 처리, 파이프라인과 인코딩 등 실제론 여러 이유가 있다. (4장에서 추가적으로 다뤄보겠다.)

- 다음 테스트 코드는 변수(메모리) `a`에 저장된 값을 `b`로 복사하는 코드이다.
	- 하나의 `mov` 명령어에서 두 메모리에 한번에 접근하는 것이 아닌 레지스터를 거치는 과정을 볼 수 있다.

```c
// mov.c
int main() {
	int a = 0xff;
	int b = a;
	return 0;
}
```

```bash
gcc -O0 -c mov.c -o mov.o
objdump -d mov.o
```

```asm
; mov 역어셈블 코드
0000000000001129 <main>:
    1129:       f3 0f 1e fa             endbr64
    112d:       55                      push   %rbp
    112e:       48 89 e5                mov    %rsp,%rbp
    1131:       c7 45 f8 ff 00 00 00    movl   $0xff,-0x8(%rbp)
    1138:       8b 45 f8                mov    -0x8(%rbp),%eax ; a -> %eax
    113b:       89 45 fc                mov    %eax,-0x4(%rbp) ; %eax -> b
    113e:       b8 00 00 00 00          mov    $0x0,%eax
    1143:       5d                      pop    %rbp
    1144:       c3                      ret
```

---

## 3.4.4. Pushing and Popping Stack Data

- 피호출자 함수가 프롤로그에서 가장 먼저(`endbr64` 제외) 수행하는 일은 호출자 스택 프레임의 기준 주소를 저장해 두는 것이다. : `push %rbp`, `push %rbx`, ...
- 이 인스트럭션의 동작은 다음 한 쌍의 인스트럭션과 동일하다.
- `%rsp`를 8바이트 감소시킨 뒤, `%rsp`가 가리키는 위치(피호출자 스택 프레임의 가장 위)에 호출자 스택 프레임의 기준 주소(`%rbp` 값)를 저장한다.

```asm
subq $8, %rsp
movq %rbp, (%rsp)
```

- 아래 코드는 3.2에서 다뤘던 `mulstore`, `mult2` 함수를 `-O0` 최적화 옵션으로 컴파일한 후 역어셈블한 코드이다.
- `mulstore`는 `sub $0x30,%rsp`로 자신의 스택 프레임을 확보한 뒤 `mult2`를 호출한다. `call`이 리턴 주소를 push하고, `mult2`의 `push %rbp`가 실행될 때마다 `%rsp`가 8바이트씩 감소하며 스택이 쌓이는 모습을 확인할 수 있다.
- `mult2` 함수는 다른 함수를 호출하지 않기 때문에(스택이 더 이상 쌓이지 않기 때문에) `sub`로 `%rsp`를 이동시켜 스택 프레임을 확보하지 않는 모습을 확인할 수 있다. 지역 변수는 `%rsp` 아래 영역(`-0x18(%rbp)` 등)을 바로 사용한다.

```asm
00000000000011d0 <mult2>:
    11d0:       f3 0f 1e fa             endbr64
    11d4:       55                      push   %rbp
    11d5:       48 89 e5                mov    %rsp,%rbp
    11d8:       48 89 7d e8             mov    %rdi,-0x18(%rbp)
    11dc:       48 89 75 e0             mov    %rsi,-0x20(%rbp)
    11e0:       48 8b 45 e8             mov    -0x18(%rbp),%rax
    11e4:       48 0f af 45 e0          imul   -0x20(%rbp),%rax
    11e9:       48 89 45 f8             mov    %rax,-0x8(%rbp)
    11ed:       48 8b 45 f8             mov    -0x8(%rbp),%rax
    11f1:       5d                      pop    %rbp
    11f2:       c3                      ret
```

```asm
00000000000011f3 <mulstore>:
    11f3:       f3 0f 1e fa             endbr64
    11f7:       55                      push   %rbp
    11f8:       48 89 e5                mov    %rsp,%rbp
    11fb:       48 83 ec 30             sub    $0x30,%rsp
    11ff:       48 89 7d e8             mov    %rdi,-0x18(%rbp)
    1203:       48 89 75 e0             mov    %rsi,-0x20(%rbp)
    1207:       48 89 55 d8             mov    %rdx,-0x28(%rbp)
    120b:       48 8b 55 e0             mov    -0x20(%rbp),%rdx
    120f:       48 8b 45 e8             mov    -0x18(%rbp),%rax
    1213:       48 89 d6                mov    %rdx,%rsi
    1216:       48 89 c7                mov    %rax,%rdi
    1219:       e8 b2 ff ff ff          call   11d0 <mult2>
    121e:       48 89 45 f8             mov    %rax,-0x8(%rbp)
    1222:       48 8b 45 d8             mov    -0x28(%rbp),%rax
    1226:       48 8b 55 f8             mov    -0x8(%rbp),%rdx
    122a:       48 89 10                mov    %rdx,(%rax)
    122d:       90                      nop
    122e:       c9                      leave
    122f:       c3                      ret
```

