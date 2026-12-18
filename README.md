# 미니 게임 팩 워크숍

GB Studio에서 만든 게임을 미니 게임 팩 게임기에 넣는 저장소입니다. GB Studio에서 ROM을 내보내고, 이 저장소에서 ROM과 Retro-Go를 하나의 이미지로 만든 뒤, USB로 ESP32-S3에 기록합니다.

## 내 게임을 게임기에 넣기

1. 수업에서 받은 ZIP을 풉니다. GitHub에서 받는 경우 **Code → Download ZIP**을 선택합니다.
2. [설치 안내](docs/installation.md)에 따라 **ESP-IDF v5.3.6**을 준비하고, 활성화된 터미널에서 압축을 푼 폴더로 이동합니다.
3. GB Studio에서 **Export → Export ROM**을 선택합니다. 기본 출력은 프로젝트 폴더의 `build/rom/game.gb`입니다. [GB Studio 내보내기 문서](https://www.gbstudio.dev/docs/build/)
4. ROM을 빌드합니다. 아래 명령의 경로는 실제 ROM 경로로 바꾸고, 공백이 있는 경로는 따옴표로 감쌉니다.

   ```text
   python tools/workshop.py doctor
   python tools/workshop.py build "path/to/my-game.gb"
   ```

5. 게임기를 USB 데이터 케이블로 연결하고, 아래의 `COM3`을 연결된 포트로 바꿉니다. macOS의 포트 예시는 `/dev/cu.usbserial-110`입니다. 이미지 이름은 빌드 완료 메시지에서 확인합니다. **이미지를 기록하면 기기의 기존 게임, 저장 데이터와 설정이 덮어써집니다.**

   ```text
   python tools/workshop.py flash "build/workshop/my-game-mini-game-pack.img" --port COM3
   ```

6. 기록이 끝나고 게임기가 재시작하면 목록에서 게임을 선택하고 **3번 버튼(확인)**을 누릅니다. 게임 메뉴가 뜨면 새 게임을 선택합니다.

[로컬 실습 체크리스트](docs/local-checklist.md) · [자세한 빌드·업로드 안내](docs/installing-games.md) · [오류 해결 및 복구](docs/troubleshooting.md) · [펌웨어 수정 안내](docs/modifying-firmware.md)

## AI에게 도움 받기

AI 도구에 저장소 폴더를 열 수 있다면 `skills/mini-game-pack/SKILL.md`를 읽어 달라고 요청합니다. 채팅에서만 쓰는 AI에는 [SKILL.md](skills/mini-game-pack/SKILL.md)와 현재 단계의 안내 문서 또는 오류 메시지를 첨부합니다.

> 이 저장소의 `skills/mini-game-pack/SKILL.md`를 읽고, 내 컴퓨터에서 빌드 환경을 확인해 줘. 필요한 도구를 설치하고, 내 GB Studio ROM으로 업로드할 이미지를 만들어 줘. 내가 직접 해야 하는 단계는 한국어로 알려 줘.

업로드 오류를 질문할 때는 운영체제, 마지막으로 성공한 단계, 실행한 명령, 오류 메시지를 함께 알려주세요. 기기 연결과 화면 확인은 [게임 빌드·업로드 안내](docs/installing-games.md)를 참고하세요.

## 워크숍 참고 자료

- [GB Studio 게임에 한글 대화 넣기](docs/gb-studio-glyph-text.md)
- [보드 준비와 테스트 기록](prepare.md)
- [워크숍 저장소](https://github.com/ethingworkshop/mini-game-pack-emulator)

이 프로젝트는 Retro-Go를 기반으로 합니다. 원본의 프로젝트 설명과 크레딧은 [Retro-Go 원본 README](README.upstream.md), 배포 조건은 [라이선스](COPYING)를 참고하세요.
