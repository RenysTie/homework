#include <iostream>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void reverse(int* arr, int start, int end) {
    while (start < end) {
        swap(&arr[start], &arr[end]);
        start++;
        end--;
    }
}

int atoi(const char* str) {
    int res = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        res = res * 10 + (str[i] - '0');
    }
    return res;
}

int main(int argc, char* argv[]) {

    int n = atoi(argv[1]);
    int* arr = new int[n];

    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    long long K;
    std::cin >> K;

    int k = (K % n + n) % n;

    if (k > 0) {
        reverse(arr, 0, n - 1);
        reverse(arr, 0, k - 1);
        reverse(arr, k, n - 1);
    }

    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << "\n";
    }

    for (int i = 0; i < n; i++) {
        std::cout << arr[i];
        if (i < n - 1) {
            std::cout << " ";
        }
    }
    std::cout << "\n";

    delete[] arr;
    return 0;
}
