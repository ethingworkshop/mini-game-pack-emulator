# 워크숍 펌웨어 수정

## Game Boy 입력 바꾸기

GB Studio 게임이 받는 방향키, A, B, Start, Select는 펌웨어에서 지정할 수 있습니다. 게임을 만든 사람이 GB Studio에서 어떤 버튼에 동작을 연결했는지 먼저 확인한 뒤, [보드 설정](../components/retro-go/targets/mini-game-pack/config.h)의 `RG_GAMEPAD_GB_MAP`을 수정합니다. 물리 배선을 나타내는 `RG_GAMEPAD_GPIO_MAP`과 런처의 위·아래·확인·뒤로 조작은 그대로 두세요.

각 줄은 `{게임에 전달할 키, 실제로 누른 버튼}` 순서입니다. 버튼 1–4는 GPIO 38–41에 대응합니다. `|`로 번호를 연결하면 그 버튼들을 함께 누를 때만 해당 줄이 적용됩니다. `RG_KEY_NONE`에는 게임 입력을 전달하지 않습니다. 선택할 수 있는 키는 `RG_KEY_LEFT`, `RG_KEY_RIGHT`, `RG_KEY_UP`, `RG_KEY_DOWN`, `RG_KEY_A`, `RG_KEY_B`, `RG_KEY_START`, `RG_KEY_SELECT`입니다.

예를 들어 3번 버튼으로 점프하게 하고 싶고 GB Studio에서 점프가 A에 연결돼 있다면, 3번 버튼 한 개를 지정한 기존 줄을 아래처럼 바꿉니다. 1+2 조합에도 A가 할당돼 있으므로, 두 입력을 모두 쓰거나 1+2 줄을 다른 키로 바꿀 수 있습니다.

```c
{RG_KEY_A, RG_WORKSHOP_BUTTON_3},\
```

누른 버튼 조합마다 한 줄만 둡니다. 출력 키를 `RG_KEY_RIGHT | RG_KEY_A`로 지정하면 한 조합으로 오른쪽과 A를 함께 전달할 수도 있습니다. 1+2+3은 Retro-Go 게임 메뉴를 여는 조합입니다. [기본 조작표](installing-games.md#버튼)

바꾼 매핑으로 [이미지를 다시 빌드하고 기기에 기록](installing-games.md)합니다. 런처에서 게임을 열고, 바꾼 버튼과 조합이 GB Studio에서 지정한 동작을 실행하는지 확인하세요.

## 화면과 팔레트

- [보드 설정](../components/retro-go/targets/mini-game-pack/config.h)에는 LCD 크기, 회전과 SPI 설정도 있습니다. 배선과 모듈에 맞는 값은 [보드 준비 기록](../prepare.md)을 참고하세요.
- [Game Boy 에뮬레이터 연결 코드](../retro-core/main/main_gbc.c)는 흑백 게임의 팔레트를 다룹니다. 기기에서는 **게임 메뉴 → Options → Emulator options → Palette**에서 바꿀 수 있습니다. Game Boy Color 모드의 게임은 게임의 색상을 사용합니다. **Options**에서 화면 크기 조정과 필터도 설정할 수 있습니다.

변경 전에 정상 동작하는 이미지를 보관합니다. 수정 뒤에는 [버튼 테스트 ROM](troubleshooting.md#버튼-테스트-이미지로-복구)으로 이미지를 새로 빌드하고 기록한 뒤, 공통 조작과 변경한 조작을 점검합니다. Git을 사용한다면 `git diff`로 의도한 수정만 들어갔는지 확인하세요.
