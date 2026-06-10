# Chess Project
객체지향프로그래밍설계 수업 4차 과제 - C++ Qt로 구현한 체스 게임

## 개발 환경
- C++
- Qt 6.11.1
- Qt Creator

## 클래스 구조
![alt text](chess_UML.png)
- MainWindow : UI 담당 (drawBoard, handleClick)
- GameManager : 게임 로직 담당 (validateMove, checkState, switchTurn)
- Board : 보드 상태 관리 (squares[8][8], movePiece)
- Piece : 기물 추상 클래스
  - King, Queen, Rook, Bishop, Knight, Pawn

## 수정사항
#### 1일차
1. 초기 화면(start page) 구현
2. 기본 클래스 구성 완료
3. 메인 플레이화면 초기 세팅 구현

#### 2일차
1. 기물 선택시 이동 가능 경로 표시
2. 보드판 테두리 추가

#### 3-4일차
1. 기본 이동 전부 구현
2. 체크, 체크메이트, 스테일메이트 상태 구현
3. 캐슬링, 앙파상, 폰 프로모션등의 특수상태 구현
4. winner page구현
5. game reset button구현

#### 5일차
1. 오류 수정(폰프로모션 위젯 오류 등)
2. 타이머 추가
3. 시작 페이지 시간 조절 기능 추가
4. 기보 확인 추가