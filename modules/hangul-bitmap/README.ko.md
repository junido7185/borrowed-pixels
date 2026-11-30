# 한글 비트맵

[English](README.md) · [MIT 라이선스](LICENSE)

현대 한글 완성형 11,172자를 8×12 단색 비트맵으로 그리는 C++20 라이브러리입니다. 초성·중성·종성의 획을 실행 중 조합합니다. 글꼴 파일이 필요 없으며 글자 하나를 만들 때 별도의 동적 메모리를 할당하지 않습니다.

## 빌드 및 실행

CMake 3.25 이상과 C++20 컴파일러를 설치한 뒤 저장소 루트에서 실행합니다. 모듈만 받았다면 해당 폴더에서 첫 명령의 `-S modules/hangul-bitmap`을 `-S .`으로 바꾸세요.

```sh
cmake -S modules/hangul-bitmap -B build/hangul -DCMAKE_BUILD_TYPE=Release
cmake --build build/hangul --config Release
ctest --test-dir build/hangul -C Release --output-on-failure
```

Linux 단일 구성 생성기에서는 `./build/hangul/bp_hangul_example U+D55C U+AE00`, Visual Studio에서는 `.\build\hangul\Release\bp_hangul_example.exe U+D55C U+AE00`을 실행하면 `한글`의 픽셀 모양을 터미널에서 볼 수 있습니다.

## 코드에서 사용하기

`<bp/hangul_bitmap.h>`를 포함하고 `bp::ComposeHangulGlyph(codepoint, rows)`를 호출합니다. `codepoint`에는 `U+AC00`부터 `U+D7A3` 사이의 유니코드 코드 포인트를 넣고, `rows`는 `std::uint8_t[12]` 배열로 준비합니다. 배열의 첫 원소가 맨 윗줄이고 각 바이트의 7번 비트가 맨 왼쪽 픽셀입니다. 범위를 벗어난 입력은 배열을 0으로 채우고 `false`를 반환합니다. UTF-8 해석과 분해형 한글 정규화, 화면에 글자를 배치하는 작업은 호출하는 쪽에서 처리합니다.

다른 CMake 프로젝트에서는 `add_subdirectory`로 모듈을 가져온 뒤 `bp::hangul_bitmap`을 링크하세요. 설치한 라이브러리를 연결하는 방법과 픽셀 하나를 읽는 예제는 [영문 API 가이드](README.md#api)에 있습니다.
