#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb/stb_image.h"

void decode_steganography(int image_data[], int data_size, std::string key) {
    if (data_size <= 0 || key.empty()) return;

    int currentIndex = 1000;          // 시작 인덱스
    size_t key_idx = 0;               // 키 인덱스 (순환)

    while (true) {
        // 항상 범위 체크
        if (currentIndex < 0 || currentIndex >= data_size) break;

        int value = image_data[currentIndex];
        if (value == 0) break;        // (char)0 == null → 종료

        std::cout << static_cast<char>(value);  // 해독 문자 출력

        // ASCII 기반 점프: 0이면 1로 보정 (너무 멀리 점프 방지 위해 16으로 제한)
        unsigned char kc = static_cast<unsigned char>(key[key_idx]);
        int step = static_cast<int>(kc % 16);
        if (step == 0) step = 1;

        currentIndex += step;                 // 다음 위치로 이동
        key_idx = (key_idx + 1) % key.size(); // 키 순환
    }
}


// DO NOT EDIT THE MAIN FUNCTION
int main() {
    const char* image_path = "secret.png";
    int width, height, channels;

    unsigned char* img_data_char = stbi_load(image_path, &width, &height, &channels, 1);

    int data_size = width * height;

    int* image_data_int = new int[data_size];
    for (int i = 0; i < data_size; ++i) {
        image_data_int[i] = (int)img_data_char[i];
    }

    stbi_image_free(img_data_char);

    std::string user_key;
    std::cout << "Of the four pillars of OOP, what is the principle of separating interface and implementation? (First letter capitalized): ";
    std::cin >> user_key;

    std::cout << "------------------------------------------" << std::endl;
    decode_steganography(image_data_int, data_size, user_key);
    std::cout << "\n------------------------------------------" << std::endl;

    delete[] image_data_int;

    return 0;
}
