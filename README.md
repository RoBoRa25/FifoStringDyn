# FifoStringDyn

An Arduino library implementing a **dynamic FIFO** for `String`, backed by a linked list.
It provides `push`, `pop`, `peek`, `clear`, `isEmpty`, and `size` operations.

## Installation
1. Download the ZIP of the library.
2. In Arduino IDE: **Sketch > Include Library > Add .ZIP Library** and select the ZIP.

## Quick example
```cpp
#include <FifoStringDyn.h>

FifoStringDyn q;

void setup() {
  Serial.begin(115200);
  q.push("one");
  q.push("two");
  q.push("three");

  String s;
  while (q.pop(s)) {
    Serial.println(s);
  }
}

void loop() {}
```

## Layout
```
FifoStringDyn/
├─ examples/
│  └─ BasicUsage/BasicUsage.ino
├─ src/
│  ├─ FifoStringDyn.h
│  └─ FifoStringDyn.cpp
└─ library.properties
```
