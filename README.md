# kakaoanalyzer

Windows PC 카카오톡에서 내보낸 대화 파일(.txt)을 읽어서 메시지를 분석하는 C 프로그램입니다.
(고급C프로그래밍및실습 · 카카오톡 분석기 프로젝트)

## 기능

| 주차 | 기능 | 상태 |
|---|---|---|
| 1주차 | 대화 파일 불러오기 | ✅ |
| 1주차 | 총 메시지 수, 참여자 수 출력 | ✅ |
| 1주차 (도전) | 참여자별 메시지 수 출력 | ✅ |
| 2주차 | 시간대 / 요일별 메시지 수 | ⬜ |
| 2주차 | 단어 빈도 | ⬜ |

## 폴더 구조

```
kakaoanalyzer/
├── main.c                  # 메뉴 출력, 입력 분기
├── variable/variable.h/c   # message 구조체, 전역 변수 (m, sender, total_m, total_member)
├── load/load.h/c           # 대화 파일 읽기 → message 배열 (이름 · 시간 · 내용 분리)
├── load/nametoid.h/c       # 이름 → id 부여 (처음 등장한 순서)
├── pr_info/pr_info.h/c     # 기본 정보 출력 (총 메시지 수, 참여자 수, 참여자별 메시지 수)
├── error/error.h/c         # 동적 메모리 해제 (freeall)
└── testdata/               # 대화 파일 넣는 곳 (저장소에는 안 올림)
```

## 빌드 & 실행

```bash
gcc -o kakaoanalyzer main.c variable/variable.c load/load.c load/nametoid.c pr_info/pr_info.c error/error.c
.\kakaoanalyzer.exe
```

대화 파일은 `testdata/week1_data.txt`에 넣어 둡니다.

## 사용법

```
========== 카카오톡 분석기 ==========
1. 파일 불러오기
2. 기본 정보 (총 메시지 수, 참여자 수)
0. 종료
선택 > 1
불러오기 성공했습니다.
선택 > 2
50000개의 메세지, 30명이 참여했습니다.
송나연님의 메세지는 총 1290개 입니다.
...
```

- `1` → 대화 파일 불러오기
- `2` → 총 메시지 수, 참여자 수, 참여자별 메시지 수 출력
- `0` → 메모리 해제 후 종료

## 주의사항

- 대화 파일은 개인정보가 들어 있으므로 저장소에 올리지 않습니다 (`testdata/`는 `.gitignore`에 등록).
- 소스 파일은 UTF-8로 저장합니다. 콘솔 한글 출력을 위해 `SetConsoleOutputCP(CP_UTF8)`을 사용합니다.
