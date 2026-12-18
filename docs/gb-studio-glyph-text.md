# GB Studio 게임에 한글 대화 넣기

GlyphTextPlugin은 GB Studio 게임 안에서 한글을 비롯한 문자를 최대 16×16 픽셀 크기로 표시하는 플러그인입니다. 이 안내는 플러그인 4.3.0의 고정 폭 설정으로 짧은 한글 대화 한 줄을 띄우는 과정입니다. GB Studio 4.3.0 이상과 글꼴 생성기를 실행할 Node.js가 필요합니다. [플러그인 원본](https://github.com/Mico27/gbs-GlyphTextPlugin) · [Node.js 다운로드](https://nodejs.org/en/download)

## 1. 예제 열기 또는 내 프로젝트에 설치하기

- 먼저 결과를 보고 싶다면 [플러그인 저장소](https://github.com/Mico27/gbs-GlyphTextPlugin)에서 **Code → Download ZIP**으로 받은 뒤 `KoreanGlyphTextPluginExample` 폴더의 프로젝트를 GB Studio에서 엽니다. 이 예제에는 갈무리11 글꼴과 생성된 에셋이 들어 있고, 글자별로 폭을 달리하는 설정이 적용되어 있습니다. [원본 예제 설명](https://github.com/Mico27/gbs-GlyphTextPlugin#media)
- 내 게임에 적용하려면 받은 ZIP의 `src/GlyphTextPlugin` 폴더 전체를 내 GB Studio 프로젝트의 `plugins/`에 복사합니다. 최종 경로는 `내 프로젝트/plugins/GlyphTextPlugin/`입니다. 프로젝트를 다시 열고 장면의 이벤트 추가 목록에서 `Glyph Text`를 검색합니다. [플러그인 설치 방법](https://github.com/Mico27/gbs-GlyphTextPlugin#project-setup) · [GB Studio 플러그인 문서](https://www.gbstudio.dev/docs/extending-gbstudio/plugins/)

## 2. 대화 입력과 글꼴 생성

1. 첫 장면의 **On Init**에 **Glyph Text: Display Dialogue** 이벤트를 추가하고 `안녕하세요!`를 입력해 프로젝트를 저장합니다. 글꼴 생성기는 저장된 프로젝트의 텍스트를 읽습니다.
2. [GNU Unifont 다운로드](https://unifoundry.com/unifont/index.html)에서 일반 Unifont의 `.hex.gz` 파일을 받아 압축을 풉니다. 아래 예시의 `unifont.hex`를 압축을 푼 실제 파일 경로로 바꿉니다. 파일을 고를 때에는 글꼴에 필요한 한글이 있는지와 재배포 조건을 확인합니다.
3. GB Studio 프로젝트 루트에서 생성기를 실행합니다. `--project .`은 현재 프로젝트를 읽고 거기에 결과를 저장합니다. macOS와 Linux에서 윤곽선만 있는 TTF·OTF를 사용하면 생성기가 지원하지 않으므로, 이 예시처럼 `.hex`를 쓰거나 비트맵이 내장된 글꼴을 사용합니다. [생성기 옵션](https://github.com/Mico27/gbs-GlyphTextPlugin#the-generator-tool)

   ```text
   node "plugins/GlyphTextPlugin/tools/make_glyph_fonts.js" --hex "path/to/unifont.hex" --project . --name cjk
   ```

4. `assets/fonts/`에 기본 글꼴 `cjk.png`와 매핑 파일 `cjk.json`, 확장 글꼴 `cjk_ext0.png` 등이 생겼는지 확인합니다. 생성기가 표시한 확장 글꼴 개수와 순서를 기록합니다.

## 3. GB Studio에서 설정하고 실행

1. **Settings → Default Font**에서 `cjk`를 지정합니다. 이 설정을 사용해 GB Studio가 한글 대사를 ROM에 인코딩합니다.
2. 첫 장면의 **On Init**에서 한글을 그리기 전에 **Glyph Text: Assign Extended Fonts**를 추가합니다. 기본 글꼴은 `cjk`로 지정하고, 확장 글꼴은 생성기가 표시한 개수와 순서대로 등록합니다.
3. 모든 장면의 **On Init**에 **Glyph Text: Reset Tile Cache**를 넣습니다. 첫 장면에서는 확장 글꼴 등록 → 캐시 초기화 → 대화 표시 순으로 둡니다. **Settings → Glyph Text**에서 **Variable width glyphs (VWF)**는 끄고, **Half-width single-byte characters**는 켠 상태로 시작합니다. [이벤트 및 설정 설명](https://github.com/Mico27/gbs-GlyphTextPlugin#engine-settings)
4. **Play**를 눌러 `안녕하세요!`가 보이는지 확인합니다. 확인한 뒤 **Export → Export ROM**으로 내보내고, [워크숍 빌드·업로드 안내](installing-games.md)에 따라 ESP32-S3에서 실행합니다.

## 글자가 비거나 깨질 때

| 증상 | 확인할 항목 |
| --- | --- |
| 처음부터 한글이 비거나 다른 글자가 나온다 | **Default Font**가 `cjk`인지, 확장 글꼴의 개수와 순서가 생성 결과와 같은지 확인합니다. |
| 새 대사에 추가한 글자만 비어 있다 | 프로젝트를 저장하고 같은 `--name cjk`로 생성기를 다시 실행합니다. 누락 글자 경고가 나오면 원본 글꼴을 확인합니다. 확장 글꼴이 늘었으면 **Assign Extended Fonts**도 갱신합니다. |
| 장면 이동 직후만 글자가 깨진다 | 해당 장면의 **On Init**에서 캐시 초기화 이벤트가 텍스트 표시보다 앞에 있는지 확인합니다. |
| 한 줄이 넘치거나 긴 대화에서 글자가 바뀐다 | 짧은 문장으로 확인합니다. 고정 폭 모드의 테두리 있는 대화창에는 16픽셀 한글이 한 줄에 최대 아홉 글자 들어갑니다. 짧은 문장은 정상인데 긴 대화에서 문제가 생기면 예약 타일 범위와 캐시를 점검합니다. |

[플러그인 문제 해결 안내](https://github.com/Mico27/gbs-GlyphTextPlugin#faq)
