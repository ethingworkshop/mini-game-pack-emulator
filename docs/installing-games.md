# 게임 빌드 및 업로드

## ROM 준비

1. GB Studio에서 게임을 실행해 시작 지점과 조작을 확인합니다.
2. **Export → Export ROM**으로 내보냅니다. 기본 파일은 프로젝트 폴더의 `build/rom/game.gb`입니다. Game Boy와 Game Boy Color ROM인 `.gb`, `.gbc`를 쓸 수 있습니다. [GB Studio 빌드 문서](https://www.gbstudio.dev/docs/build/)
3. 필요하면 SameBoy나 mGBA에서 ROM을 먼저 열어 봅니다. 아래 조작표에 맞춰 게임에 필요한 방향키와 동시 입력을 테스트합니다.

## 이미지 만들기

[설치 안내](installation.md)에 따라 ESP-IDF 터미널을 열고 워크숍 저장소 폴더에서 실행합니다.

```text
python tools/workshop.py build "path/to/my-game.gb"
```

명령은 ROM을 확인하고, ESP32-S3용 Retro-Go 런처와 에뮬레이터를 빌드한 뒤, ROM 한 개를 내부 저장소에 넣습니다. 성공하면 **이미지 생성 및 ROM 검증 완료**와 함께 `build/workshop/` 아래의 출력 경로가 표시됩니다. 파일명에는 영문, 숫자, 하이픈, 밑줄이 사용되며, 나머지 글자는 정리됩니다. 이름이 같은 이미지는 새 빌드가 성공하면 교체됩니다.

게임 저장소 전체 용량은 2 MiB입니다. 파일 시스템과 저장 데이터에 공간이 필요하므로 실제 ROM은 그보다 작아야 합니다. 이미지 생성 중 ROM이 들어가지 않으면 GB Studio 프로젝트의 그래픽, 사운드, 씬 등을 줄여 다시 내보냅니다.

## USB로 기록하기

1. 보드의 USB-시리얼 포트에 데이터 케이블을 꽂습니다. 터미널에서 `python tools/workshop.py doctor`를 실행하고, 분리했을 때 사라지는 포트 이름을 확인합니다. Windows는 `COM3`과 같은 형태이고 Linux는 `/dev/ttyUSB0` 또는 `/dev/ttyACM0`과 같은 형태입니다.
2. 기존 게임, 저장 데이터와 설정을 덮어써도 되는 워크숍 기기에만 아래 명령을 실행합니다. `--port`에는 확인한 포트 이름을 넣습니다. 이 도구는 워크숍 전체 이미지를 주소 `0x0`에 기록합니다. [ESP32-S3 플래싱 문서](https://docs.espressif.com/projects/esptool/en/release-v4/esp32s3/esptool/flashing-firmware.html)

   ```text
   python tools/workshop.py flash "build/workshop/my-game-mini-game-pack.img" --port COM3
   ```

3. **기록 완료**가 나올 때까지 케이블을 연결해 둡니다. 재시작 후 목록에서 **3번 버튼(확인)**으로 게임을 선택하고 새 게임을 실행합니다.

## 버튼

버튼 1, 2, 3, 4는 각각 GPIO 38, 39, 40, 41에 연결됩니다. 게임을 열 때는 런처에서 **3번(확인) → New game**을 선택합니다.

| 누르는 버튼 | 런처와 Retro-Go 메뉴 | GB Studio 게임의 기본 입력 |
| --- | --- | --- |
| 1 (GPIO 38) | 위 | 왼쪽 |
| 2 (GPIO 39) | 아래 | 오른쪽 |
| 3 (GPIO 40) | 확인 | 위 |
| 4 (GPIO 41) | 뒤로 | 아래 |
| 1+2 | Select | A |
| 3+4 | Start | B |
| 1+3 | 왼쪽 | 미지정 |
| 2+3 | 오른쪽 | Start |
| 2+4 | — | 미지정 |
| 1+4 | — | Select |
| 1+2+3 | 메뉴 | Retro-Go 게임 메뉴 |

조합을 입력할 때는 해당 버튼을 함께 누릅니다. 게임에 맞춰 조합을 바꾸려면 [펌웨어의 Game Boy 입력 바꾸기](modifying-firmware.md#game-boy-입력-바꾸기)를 참고하세요.

게임을 공유할 때는 수업에서 안내한 Discord 채널에 제목, 조작법, 공유할 권한이 있는 ROM이나 플레이 영상 링크를 올립니다. 에셋의 배포 조건과 필요한 크레딧을 확인하세요. 미완성 게임도 화면 공유로 소개할 수 있습니다.
