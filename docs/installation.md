# 설치하기

저장소는 [GitHub](https://github.com/ethingworkshop/mini-game-pack-emulator)에서 **Code → Download ZIP**으로 받을 수 있습니다. 압축을 푼 폴더의 최상위에 `README.md`와 `tools/workshop.py`가 있어야 합니다. Windows에서는 `C:\work\mini-game-pack-emulator`처럼 짧은 영문 경로를 사용하면 ESP-IDF 도구의 경로 제한을 피할 수 있습니다. [Espressif Windows 설치 안내](https://docs.espressif.com/projects/esp-idf/en/v5.3.6/esp32s3/get-started/windows-setup.html)

## Windows

1. Espressif의 ESP-IDF 도구 설치 프로그램에서 **v5.3.6**을 선택합니다. 설치 프로그램이 Python, Git, CMake, Ninja, ESP32-S3 컴파일러를 설치합니다. [Espressif Windows 설치 안내](https://docs.espressif.com/projects/esp-idf/en/v5.3.6/esp32s3/get-started/windows-setup.html)
2. 설치가 끝나면 시작 메뉴에서 v5.3.6용 **ESP-IDF Command Prompt** 또는 **ESP-IDF PowerShell**을 엽니다. 아래 경로를 압축을 푼 실제 경로로 바꿉니다.

   ```text
   cd C:\work\mini-game-pack-emulator
   python tools/workshop.py doctor
   ```

## macOS 및 Linux

운영체제에 맞는 기본 패키지를 먼저 설치합니다. macOS에서 Homebrew를 쓰는 경우 `brew install cmake ninja dfu-util`을 실행합니다. Git 실행 시 Xcode 명령줄 도구 설치가 필요하면 `xcode-select --install`을 실행합니다. Linux 패키지는 배포판별 안내를 따릅니다. [Espressif macOS 및 Linux 설치 안내](https://docs.espressif.com/projects/esp-idf/en/v5.3.6/esp32s3/get-started/linux-macos-setup.html)

1. 다음 명령으로 ESP-IDF와 서브모듈을 받고 ESP32-S3용 도구를 설치합니다.

   ```sh
   mkdir -p "$HOME/esp"
   cd "$HOME/esp"
   git clone --branch v5.3.6 --recursive https://github.com/espressif/esp-idf.git esp-idf-v5.3.6
   ./esp-idf-v5.3.6/install.sh esp32s3
   ```

2. 새 터미널을 열 때마다 아래 명령으로 ESP-IDF를 활성화합니다. `cd` 뒤에는 워크숍 저장소를 압축 푼 실제 경로를 넣습니다.

   ```sh
   . "$HOME/esp/esp-idf-v5.3.6/export.sh"
   cd "$HOME/Downloads/mini-game-pack-emulator"
   python tools/workshop.py doctor
   ```

`doctor`가 **빌드 도구 확인 완료**를 출력하면 [게임 빌드·업로드](installing-games.md)로 이동합니다. USB 포트 목록이 비어 있으면 게임기를 연결한 뒤 다시 실행합니다.

강사용 검증 범위는 [보드 준비 기록](../prepare.md)에 정리되어 있습니다.
