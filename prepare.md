# 미니 게임 팩 보드 준비 및 시험 기록

학생용 설치와 업로드는 [README](README.md)에서 시작합니다. 이 문서는 강사가 수업 전에 보드, LCD, 버튼, 이미지와 복구 절차를 점검할 때 사용합니다.

## 워크숍 보드 배선

대상은 듀얼 USB ESP32-S3, 6핀 SWIFT-LCD-20, 택트 스위치 네 개입니다. 실제 모듈 표기와 핀 라벨을 먼저 확인한 뒤 아래 표를 적용합니다. 각 스위치의 반대쪽은 GND에 연결합니다. 입력은 풀업을 쓰며 눌렀을 때 낮은 신호를 읽습니다. [워크숍 타깃 설정](components/retro-go/targets/mini-game-pack/config.h)

| 연결 | ESP32-S3 | 기능 |
| --- | --- | --- |
| LCD `G` | GND | 공통 접지 |
| LCD `V` | `3V3` | LCD 전원 |
| LCD `SCL` | GPIO 17 | SPI 클럭 |
| LCD `SDA` | GPIO 16 | SPI MOSI |
| LCD `DC` | GPIO 15 | 데이터·명령 선택 |
| LCD `CS` | GPIO 14 | 칩 선택, 활성 로우 |
| 스위치 1 | GPIO 38 | 메뉴 위 / 게임 왼쪽 |
| 스위치 2 | GPIO 39 | 메뉴 아래 / 게임 오른쪽 |
| 스위치 3 | GPIO 40 | 메뉴 확인 / 게임 위 |
| 스위치 4 | GPIO 41 | 메뉴 뒤로 / 게임 아래 |

USB 포트를 아래쪽에 두면 시험에 사용한 보드의 오른쪽 헤더에 GPIO 38–41이 이어져 있습니다. 오른쪽 맨 아래 5V 아래에 있는 GND에 스위치 접지를 연결합니다. LCD 신호는 왼쪽 헤더에 있습니다. GPIO 35–37은 Octal 플래시나 PSRAM이 사용할 수 있습니다. GPIO 39–41은 외부 핀 JTAG 설정에서 디버깅 신호로 쓰이므로 위 배치는 기본 USB JTAG 라우팅을 전제로 합니다. [시험 보드 판매처 핀 배치](https://ae-pic-a1.aliexpress-media.com/kf/S98171e8bf2fd445fb123c4292e2bb8c9y.jpg) · [ESP32-S3 GPIO 안내](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html#gpio-summary) · [ESP32-S3 JTAG 설정](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/jtag-debugging/configure-other-jtag.html)

실제 시험에서 SDA와 SCL 점퍼를 바꿔 끼운 뒤 화면이 나왔습니다. 점퍼 선 색상보다 LCD의 핀 라벨과 도통 측정으로 경로를 확인하세요. 시험 당시 ESP32-S3는 리비전 0.2, 플래시 16 MB, PSRAM 약 8 MB였습니다. 이후 보드가 교체되었다는 보고가 있었으며, 교체 보드의 모델과 실제 배선 및 GPIO 38–41 조작은 실물 확인이 필요합니다.

## LCD와 펌웨어 설정

SWIFT-LCD-13은 1.3인치 240×240, SWIFT-LCD-20은 2.0인치 240×320입니다. 둘 다 ST7789 4선 SPI를 사용합니다. 현재 타깃은 LCD-20을 회전해 320×240으로 출력합니다. 6핀 커넥터에서 리셋과 백라이트는 모듈이 처리하여 펌웨어는 전용 GPIO를 할당하지 않습니다. 이전 테스트 이미지의 GPIO 12/11/9/10은 각각 SCL/SDA/DC/CS였으며, 현재 타깃은 위 표를 따릅니다. 전원을 껐다 켠 뒤 방향, 네 가장자리, 색을 확인합니다. [Swift LCD 사양과 핀 정의](https://github.com/nulllaborg/swift-lcd#specifications)

- [타깃 설정](components/retro-go/targets/mini-game-pack/config.h)에서 LCD, GPIO, 버튼 극성을 확인합니다.
- [ESP-IDF 기본 설정](components/retro-go/targets/mini-game-pack/sdkconfig)은 16 MB 플래시, 40 MHz Quad PSRAM을 사용합니다. PSRAM이 없는 경우에도 부팅하도록 설정되어 있으므로 실제 게임 실행 여부를 따로 확인합니다.
- [파티션 구성](components/retro-go/targets/mini-game-pack/partitions.csv)의 내부 FAT 저장소 `vfs`는 2 MiB이며 기기에서 `/sd`로 마운트됩니다. 교육용 전체 이미지는 부트로더, 런처, 에뮬레이터, ROM 한 개를 포함합니다.

## 강사 사전 점검

1. [설치 안내](docs/installation.md)로 ESP-IDF v5.3.6을 시작하고 `python tools/workshop.py doctor`를 실행합니다. 새 ZIP으로 받은 폴더에서도 같은 절차로 확인합니다.
2. [버튼 테스트 ROM](docs/troubleshooting.md#버튼-테스트-이미지로-복구)과 GB Studio에서 내보낸 ROM을 각각 빌드합니다.
3. 수업에 사용할 실물 보드에 [게임 업로드 절차](docs/installing-games.md#usb로-기록하기)를 실행하고 아래 표에 결과를 적습니다. LCD와 게임이 정상 동작한 테스트 이미지를 복구용으로 따로 보관합니다.
4. 강사용으로 ROM, 보드 사진, 복구 이미지를 준비합니다. 학생에게는 저장소 ZIP과 [설치 안내](docs/installation.md)를 공유합니다.

macOS에서 테스트 `.gb` 전체 이미지 빌드와, 수업용 ZIP을 푼 폴더에서 별도 `.gbc` 전체 이미지 빌드를 확인했습니다. 버튼 테스트 ROM은 호스트에서 Retro-Go Game Boy 코어로 실행해 화면과 방향·A/B 입력을 확인했습니다. 수업용 보드의 새 펌웨어 업로드, LCD와 스위치, Windows 및 Linux 설치·업로드는 현장 점검 항목입니다.

## LCD 테스트 기록

아래는 기존 작업 폴더에서 진행한 기록입니다. 로그 경로는 당시 작업 폴더 기준입니다.

| 시험 | 관찰 결과 |
| --- | --- |
| 2026-11-29 Automatron 전체 이미지 | `automatron_jam-mini-game-pack.img`에 런처, 에뮬레이터, Automatron ROM이 들어 있었습니다. `/dev/cu.usbserial-110`에서 주소 `0x0`에 기록하고 해시 검증과 재시작에 성공했습니다. UART에서 PSRAM 할당, `/sd` 마운트, GBC 목록과 320×240 화면 초기화를 확인했습니다. LCD는 어두웠고, 당시 확인 입력은 GPIO 42여서 현재 버튼 배치는 검증하지 못했습니다. 로그는 `.local/mini-game-pack-boot.log`입니다. |
| LCD 초기화 순서 변경 및 재기록 | ST7789 소프트웨어 리셋 이후 150 ms 대기하고, 슬립 해제 → RGB565 → 일반 표시 모드 순으로 변경했습니다. 런처 `0x10000`과 에뮬레이터 `0x110000`의 기록을 검증하고 `vfs`를 보존했습니다. 두 차례 모두 Automatron이 UART에 표시됐으나 화면은 어두웠습니다. 로그는 `.local/mini-game-pack-lcd-retest.log`와 `.local/mini-game-pack-lcd-reflash.log`입니다. |
| 제조사 SPI 핀 설정 | SCL 17, SDA 16, DC 15, CS 14로 다시 빌드했습니다. 동일 보드에서 기록과 부팅을 확인했으나 LCD는 어두웠습니다. 케이블의 실제 신호와 LCD 전압은 측정하지 못했습니다. 로그는 `.local/mini-game-pack-vendor-boot.log`입니다. |
| 케이블과 LCD 교차 시험 | 케이블 두 개와 LCD 두 개를 네 가지로 조합했으며 모두 어두웠습니다. 공통 전원 경로와 커넥터 접점을 확인 대상으로 정했습니다. |
| Arduino 독립 시험 | Arduino ESP32 코어 3.3.11과 Adafruit ST7789로 흰 화면에 검은 `hello world`를 표시하는 스케치를 기록했습니다. UART 115200에서 그리기 명령이 전송됐으나 LCD는 어두웠습니다. 로그는 `.local/swift-lcd-arduino-boot.log`입니다. |
| 3.3 V 백라이트 및 1 MHz SPI 시험 | LCD `V`에 3.3 V를 연결하자 백라이트가 켜졌습니다. `/dev/cu.usbserial-10`에서 Arduino `app0`에 1 MHz 스케치를 기록했습니다. UART에 흰색, 빨강, 초록, 파랑이 전송됐지만 화면은 고정됐습니다. 이 보드는 Arduino 파티션으로 바뀌어 앱만 덮는 방식 대신 워크숍 전체 이미지로 복구해야 합니다. 로그는 `.local/swift-lcd-arduino-slow-boot.log`입니다. |
| SDA/SCL 점퍼 교체 후 화면 출력 | 초기 도통 측정은 GPIO 14/15에서 `007`, 16/17에서 `1`이었고, 다시 측정했을 때 16/17도 `007`이었습니다. GPIO별 4초 간격 스케치는 컴파일됐으나 기록 전에 흰 화면이 나타났습니다. 같은 1 MHz 펌웨어 상태에서 SDA/SCL 점퍼를 바꿔 끼운 후 화면이 나왔습니다. 선이 서로 뒤바뀌었거나 접점이 다시 맞물렸을 수 있습니다. 케이블 핀 순서와 전체 색상 순환은 확인되지 않았습니다. |

[Swift LCD 제조사 예제](https://github.com/nulllaborg/swift-lcd#esp32-arduino-ide-demo) · [Adafruit ST7789 초기화 코드](https://github.com/adafruit/Adafruit-ST7735-Library/blob/master/Adafruit_ST7789.cpp)

화면이 어두우면 USB 전원을 끈 상태에서 LCD `V` → `3V3`, `G` → `GND`와 커넥터 장착 상태를 확인합니다. 강사는 전원을 연결한 상태에서 LCD `V`와 `G` 사이의 전압을 측정하고 백라이트가 켜지는지 기록합니다. 신호선을 점검할 때는 전원을 끄고 GPIO 14–17과 LCD CS/DC/SDA/SCL 사이의 도통을 확인합니다. LCD-13 제조사 도면의 직선형 6핀과 2×3 풋프린트는 핀 번호가 다르므로 LCD-20 실물의 라벨을 기준으로 합니다. [제조사 회로도](https://github.com/nulllaborg/swift-lcd/blob/main/picture/schematic_diagram.png)

강사용 진단 코드로 [1 MHz 색상 시험](tools/diagnostics/swift_lcd_20/swift_lcd_20.ino)과 [GPIO 전압 시험](tools/diagnostics/swift_lcd_pin_test/swift_lcd_pin_test.ino)이 있습니다. 전압 시험은 115200 시리얼 모니터에서 `1`은 CS, `2`는 DC, `3`은 SDA, `4`는 SCL을 선택해 약 0 V와 3.3 V가 번갈아 나타나는지 점검합니다. 진단 후에는 [전체 워크숍 이미지](docs/troubleshooting.md#버튼-테스트-이미지로-복구)를 다시 기록합니다.

## Wokwi 보드와 LCD 불러오기

1. 새 ESP32-S3 프로젝트의 코드 편집기에서 **F1 → Load custom board file…**을 열고, `board.json`과 `board.svg`가 있는 [보드 폴더](components/retro-go/targets/mini-game-pack/wokwi/dual-usb-esp32-s3/)를 선택합니다. [Wokwi 커스텀 보드 안내](https://github.com/wokwi/wokwi-boards#testing-a-custom-board)
2. 다이어그램 편집기에서 **+ → Custom Chip**을 선택합니다. 이름을 `swift-lcd-20`으로 지정하고 언어로 **C**를 고릅니다. 생성된 파일을 [LCD JSON](components/retro-go/targets/mini-game-pack/wokwi/swift-lcd-20.chip.json)과 [LCD C 코드](components/retro-go/targets/mini-game-pack/wokwi/swift-lcd-20.chip.c) 내용으로 바꿉니다. [Wokwi 커스텀 칩 안내](https://docs.wokwi.com/chips-api/getting-started#getting-started)
3. [워크숍 다이어그램](components/retro-go/targets/mini-game-pack/wokwi/diagram.json)의 내용을 프로젝트 `diagram.json`에 붙여 넣습니다. 왼쪽·오른쪽 화살표가 버튼 1·2, `Z`가 버튼 3, `1`이 버튼 4에 대응합니다. 버튼 조합은 [조작표](docs/installing-games.md#버튼)를 참고하세요.

## 보드별 시험표

- 날짜 및 보드 리비전
- 모듈 표기, 플래시 및 PSRAM
- LCD 모델, 기본 해상도 및 화면 방향
- 변경된 핀과 실제 배선
- 펌웨어 이미지와 Git 리비전
- USB 직렬 포트

| 항목 | 점검 방법 | 결과 |
| --- | --- | --- |
| USB와 플래싱 | 포트를 확인하고 전체 이미지를 기록한 뒤 esptool 검증을 확인합니다. | 대기 |
| 부팅과 저장소 | 버튼을 놓고 부팅합니다. UART 오류와 `vfs`의 `/sd` 마운트 여부를 살핍니다. | 대기 |
| LCD | 런처 방향, 가장자리, 색, 깜박임을 확인합니다. | 대기 |
| 개별 버튼 | 위, 아래, 확인, 뒤로를 누르고 놓으며 반복 입력이 끝나는지 살핍니다. | 대기 |
| 게임 입력 | 네 방향과 A/B·Start·Select 조합을 확인합니다. [기본 조작표](docs/installing-games.md#버튼) | 대기 |
| 게임 메뉴 | 1+2+3으로 메뉴를 열어 3번(확인)과 4번(뒤로)을 시험한 뒤 게임으로 돌아옵니다. | 대기 |
| 재부팅 | 전원을 껐다 켜고 발생했던 문제를 다시 점검합니다. | 대기 |

## 이전 3버튼 시제품

한 제안은 동일한 6핀 LCD 배선과 GPIO 7(이전·왼쪽), 47(다음·오른쪽), 42(A)를 썼습니다. 해당 제안에서 GPIO 7+42는 B이고 7+47+42는 메뉴였습니다.

초기 휴대형 보드는 ESP32-S3 N16R8(16 MB 플래시, 8 MB Octal PSRAM)과 ST7789V 240×320 LCD였습니다. 화면은 90° 회전해 오프셋 없이 320×240으로 표시했고, 내부 저장소는 `vfs`로 마운트했습니다. LCD 배선은 전원 3.3 V, GND, MOSI 11, SCK 12, CS 10, DC 9, RST 8, BL 3.3 V였고 MISO는 연결하지 않았습니다. 버튼은 21, 47, 42였습니다. esptool 기록을 검증했고 Underworld에서 GPIO 42로 게임을 실행하고 GPIO 47로 오른쪽 이동을 확인했습니다. 방향+A 동시 입력은 당시 이미지 검증까지 진행했습니다.
