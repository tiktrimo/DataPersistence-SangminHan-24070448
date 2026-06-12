# DataPersistence-SangminHan-24070448

> **[POC Stage]** 현재 개념 검증(Proof of Concept) 단계입니다. 구현 코드는 포함되지 않습니다.

## POC: 데이터 영속성 처리

반도체 시료 생산주문관리 시스템의 데이터 저장·불러오기 구조 검증을 위한 PoC 레포지토리입니다.

## 개발 환경

- **언어**: C++
- **IDE**: Visual Studio
- **저장 포맷**: JSON 파일

## 목적

- JSON 파일로 데이터를 저장하고 불러오는 구조 검증
- CRUD (Create / Read / Update / Delete) 전체 흐름 확인
- 애플리케이션 재시작 후에도 데이터 유지 (데이터 영속성) 확인

## 폴더 구조

```
DataPersistence-SangminHan-24070448/
  src/
    model/       - 저장 대상 도메인 객체 (*.h, *.cpp)
    repository/  - JSON 파일 기반 CRUD 구현체 (*.h, *.cpp)
  data/          - JSON 데이터 파일 저장 위치
  DataPersistence.sln
```

## 빌드 및 실행 결과

```
[CREATE] 시료 3종 + 주문 2건 저장
[READ]   전체 목록 정상 조회
[UPDATE] S-001 재고 100 -> 70ea, 주문 PRODUCING -> CONFIRMED
[DELETE] S-002 삭제 후 시료 수: 2종
[PERSIST] 재시작 후 재로드 - 변경된 상태(재고 70ea, CONFIRMED) 유지 확인
```

- Build: MSBuild Debug|x64 — 에러/경고 없음
- 데이터 영속성(파일 재로드) 검증 완료

## 저장 방식

| 항목 | 내용 |
|------|------|
| 저장 포맷 | JSON |
| 저장 위치 | data/ 디렉토리 |
| 주요 기능 | 시료·주문 데이터 CRUD |
