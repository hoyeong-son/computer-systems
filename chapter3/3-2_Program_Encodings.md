- 범용 레지스터 : 정수 데이터, 메모리 주소를 자유롭게 저장할 수 있는 레지스터
- 특수 목적 레지스터 : PC, IR, AC 등 특수한 목적을 위한 레지스터

- x86-64 인스트럭션들은 1~15Byte 가변 길이 명령어를 사용한다.
- 인스트럭션의 형식은 주어진 시작 위치에서부터 바이트들을 기계어 인스트럭션으로 유일하게 디코딩할 수 있도록 설계한다.
	- `push %rax`: `push r64` 명령어의 기본 Opcode는 `0x50`이며 `%rax`의 레지스터 번호는 `0`으로 둘을 합친 `0x50`이 인스트럭션의 byte이다.
		- `0x50`은 유일한 인스트럭션 바이트 구조이며 `0x50`으로 시작하는 2바이트 이상의 인스트럭션은 존재하지 않는다.
	- `0x48`(REX 접두사)는 1byte 그 자체로써 인스트럭션의 역할을 하지 못한다.
		- 뒷 byte를 추가적으로 합쳐야 의미가 존재한다.

- 컴파일러를 거친 어셈블리 코드의 `.`으로 시작하는 모든 라인은 어셈블러와 링커에 지시하기 위한 directive들이다.

- 아래 두 코드는 링커를 거치기 이전인 `mstore.o`와 거친 이후의 `prog`의 역어셈블러 추출 결과이다.
	- 링커가 이 코드의 위치를 다른 주소 영역으로 이동하였다.
	- call instruction이 함수 mult2를 호출할 때 사용해야 하는 주소를 채웠다.
		- 링커는 함수 실행 코드에 그 함수의 메모리 주소(가상 주소)와 정확히 연결해준다.

```asm
0000000000000000 <mulstore>:
   0:   f3 0f 1e fa             endbr64
   4:   53                      push   %rbx
   5:   48 89 d3                mov    %rdx,%rbx
   8:   e8 00 00 00 00          call   d <mulstore+0xd>
   d:   48 89 03                mov    %rax,(%rbx)
  10:   5b                      pop    %rbx
  11:   c3                      ret
```

```asm
00000000000011cc <mult2>:
    11cc:       f3 0f 1e fa             endbr64
    11d0:       48 89 f8                mov    %rdi,%rax
    11d3:       48 0f af c6             imul   %rsi,%rax
    11d7:       c3                      ret

00000000000011d8 <mulstore>:
    11d8:       f3 0f 1e fa             endbr64
    11dc:       53                      push   %rbx
    11dd:       48 89 d3                mov    %rdx,%rbx
    11e0:       e8 e7 ff ff ff          call   11cc <mult2> ; mult2 위치
    11e5:       48 89 03                mov    %rax,(%rbx)
    11e8:       5b                      pop    %rbx
    11e9:       c3                      ret
```
