To install Emscripten:

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
emcc -v # version check
```

Build for NodeJS/React.js/Browser a+b:

```cpp
#include <emscripten.h>

extern "C" {

EMSCRIPTEN_KEEPALIVE
int add(int a, int b) {
    return a + b;
}

}
```

```bash
emcc crypto.cpp \
  -O3 \
  -s MODULARIZE=1 \
  -s EXPORT_ES6=1 \
  -s ENVIRONMENT=web,node \
  -s EXPORTED_RUNTIME_METHODS='["cwrap"]' \
  -o crypto.js
```


For XOR method:

```cpp
#include <stdint.h>
#include <string.h>
#include <emscripten.h>

extern "C" {

EMSCRIPTEN_KEEPALIVE
void xor16_safe(uint8_t* out,
                const uint8_t* a,
                const uint8_t* b)
{
    uint64_t x0, x1, y0, y1;

    memcpy(&x0, a,     8);
    memcpy(&x1, a + 8, 8);
    memcpy(&y0, b,     8);
    memcpy(&y1, b + 8, 8);

    x0 ^= y0;
    x1 ^= y1;

    memcpy(out,     &x0, 8);
    memcpy(out + 8, &x1, 8);
}

}
```

```bash
emcc crypto.cpp \
  -O3 \
  -s MODULARIZE=1 \
  -s EXPORT_ES6=1 \
  -s ENVIRONMENT=web,node \
  -s EXPORTED_FUNCTIONS='["_malloc","_free"]' \
  -s EXPORTED_RUNTIME_METHODS='["cwrap","HEAPU8"]' \
  -o crypto.js
```