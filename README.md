# DataPersistence-SangminHan-24070448

> **[POC Stage]** 현재 개념 검증(Proof of Concept) 단계입니다. 구현 코드는 포함되지 않습니다.

## POC: 데이터 영속성 처리

반도체 시료 생산주문관리 시스템의 데이터 저장·불러오기 구조 검증을 위한 PoC 레포지토리입니다.

## 목적

- 선택한 저장 방식(JSON 파일)으로 데이터를 저장하고 불러오는 구조 검증
- CRUD (Create / Read / Update / Delete) 전체 흐름 확인
- 애플리케이션 재시작 후에도 데이터 유지 (데이터 영속성) 확인

## 폴더 구조

```
src/
  model/       - 저장 대상 도메인 객체 정의
  repository/  - 파일 기반 CRUD 구현체
data/          - 실제 데이터 저장 파일 (JSON)
```

## 저장 방식

| 항목 | 내용 |
|------|------|
| 저장 포맷 | JSON |
| 저장 위치 | data/ 디렉토리 |
| 주요 기능 | 시료·주문 데이터 CRUD |
