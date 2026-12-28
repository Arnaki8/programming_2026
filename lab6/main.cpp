#include <iostream>

int main() {
    unsigned char data[] = {
        0xF9, 0xFF, 0x6A, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xA0, 0x00, 0x00, 0x00, 0xB0, 0x40, 0x00, 0x00,
        0x44, 0xC1, 0x7E, 0xFF,
    };

    // Порядок типов: long long, short, float, float, short
    const long long *p_long_long = reinterpret_cast<const long long *>(data + 0);
    const short     *p_short1    = reinterpret_cast<const short *>(data + 8);
    const float     *p_float1    = reinterpret_cast<const float *>(data + 10);
    const float     *p_float2    = reinterpret_cast<const float *>(data + 14);
    const short     *p_short2    = reinterpret_cast<const short *>(data + 18);

    std::cout << "long long: " << *p_long_long << std::endl;
    std::cout << "short: "     << *p_short1    << std::endl;
    std::cout << "float: "     << *p_float1    << std::endl;
    std::cout << "float: "     << *p_float2    << std::endl;
    std::cout << "short: "     << *p_short2    << std::endl;

    return 0;
}
