#pragma once
#include <istream>
#include <ostream>

template <typename T>
void write_raw(std::ostream &out, const T &value) {
    out.write(reinterpret_cast<const char *>(&value), sizeof(value));
}

template <typename T>
bool read_raw(std::istream &in, T &value) {
    in.read(reinterpret_cast<char *>(&value), sizeof(value));
    return static_cast<bool>(in);
}

template <int N>
bool read_text(std::istream &in, char (&text)[N]) {
    in.read(text, N);
    text[N - 1] = '\0'; // на випадок зіпсованого файлу
    return static_cast<bool>(in);
}
