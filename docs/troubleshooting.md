# 오류 해결과 복구

| 증상 | 확인할 항목 |
| --- | --- |
| ESP-IDF 버전 또는 도구를 찾지 못함 | [설치 안내](installation.md)에 따라 v5.3.6 환경을 활성화한 뒤 `python tools/workshop.py doctor`를 다시 실행합니다. |
| ROM 헤더 검사 실패 | GB Studio에서 **Export ROM**을 다시 실행하고, 내보낸 `.gb` 또는 `.gbc` 파일을 지정합니다. |
| FAT 이미지 생성 실패 | 이미지에 들어가는 ROM 크기를 줄입니다. ROM 경로는 따옴표로 감쌉니다. Windows에서는 저장소와 ESP-IDF 설치 경로도 확인합니다. |
| 포트가 목록에 없음 | 데이터 전송이 되는 USB 케이블과 보드의 USB-시리얼 포트를 사용합니다. 허브를 빼고 직접 연결합니다. Windows 장치 관리자에서 새 장치가 생기면 연결된 USB-시리얼 칩에 맞는 제조사 드라이버를 확인합니다. |
| 포트에 접근할 수 없음 | Arduino IDE나 시리얼 모니터에서 포트를 닫습니다. Linux에서는 해당 포트의 장치 그룹 권한을 확인합니다. 권한을 추가한 경우 로그아웃 후 다시 로그인합니다. |
| `Failed to connect` | 보드에 **BOOT**와 **RESET/EN** 버튼이 있다면 **BOOT**를 누른 채 **RESET/EN**을 눌렀다 놓고, **BOOT**를 놓아 다운로드 모드로 들어갑니다. 포트를 확인하고 업로드 명령을 다시 실행합니다. |
| 기록 후 화면에 게임이 나타나지 않음 | 버튼을 누르지 않은 상태로 전원을 다시 연결합니다. 아래 테스트 ROM으로 재현 여부를 확인합니다. LCD 백라이트만 켜지면 강사와 함께 [LCD 테스트 기록](../prepare.md#lcd-테스트-기록)을 확인합니다. |

포트 연결과 다운로드 모드에 관한 자세한 내용은 Espressif 안내를 참고하세요. [플래싱 오류 해결](https://docs.espressif.com/projects/esptool/en/release-v4/esp32s3/troubleshooting.html) · [ESP32-S3 부팅 모드](https://docs.espressif.com/projects/esptool/en/release-v4/esp32s3/advanced-topics/boot-mode-selection.html)

## 버튼 테스트 이미지로 복구

워크숍용 테스트 ROM으로 게임 문제와 기기 문제를 구분할 수 있습니다. 이 ROM은 Retro-Go에서 별도 부팅 ROM 없이 실행하는 버튼 점검용입니다.

```text
python examples/make-demo-rom.py build/workshop/mini-game-demo.gb
python tools/workshop.py build build/workshop/mini-game-demo.gb
python tools/workshop.py flash build/workshop/mini-game-demo-mini-game-pack.img --port COM3
```

`COM3`은 실제 포트로 바꿉니다. 이 작업은 기기 저장 내용을 덮어씁니다. 런처에서 테스트 ROM을 열면 네모가 보입니다. 기본 매핑에서 버튼 1–4는 네모를 왼쪽·오른쪽·위·아래로 움직입니다. 1+2(A)로 밝게, 3+4(B)로 어둡게 바꿉니다. Start와 Select는 해당 입력을 사용하는 게임에서 확인합니다. 강사가 제공한 검증된 복구 이미지가 있다면 그 파일을 같은 `flash` 명령으로 기록할 수 있습니다.

Discord에 질문할 때는 운영체제, 실행한 명령, 포트 이름, 오류 메시지와 기기 화면 상태를 함께 알려주세요.
