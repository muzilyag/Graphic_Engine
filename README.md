# graphic_engine

Требует установленные `engine_math` и `engine_logger` в `CMAKE_PREFIX_PATH`.

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH="$PWD\..\engine_sdk"
cmake --build build
cmake --install build --prefix "$PWD\..\engine_sdk"
```