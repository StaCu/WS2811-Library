#pragma once

template<uint16_t n>
class FourBitArray {
  
  constexpr uint16_t size = (n % 2 == 0) ? (n / 2) : (n / 2 + 1);
  
  uint8_t data[size];
  
  FourBitArray() {
    clear();
  }
  
  void clear() {
    for (uint16_t i = 0; i < size; i++) {
      data[i] = 0;
    }
  }
  
  uint8_t get(uint16_t idx) {
    if (idx & 0b1) {
      return data[idx >> 1] >> 4;
    } else {
      return data[idx >> 1] & 0b1111;
    }
  }
  
  void set(uint16_t idx, uint8_t value) {
    uint8_t old = data[idx >> 1];
    if (idx & 0b1) {
      old = (old & 0b00001111) | (value << 4);
    } else {
      old = (old & 0b11110000) | (value & 0b00001111);
    }
    data[idx >> 1] = old;
  }
  
};
