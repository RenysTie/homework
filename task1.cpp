#include <iostream>

int lenn(const char* s) {
    int len = 0;
    if (s[0] == '-') {
        s++;
    }
    while (s[len] != '\0' and s[len] != '.') {
        len++;
    }
    return len;
}

int main(int argc, char* argv[]) {
    const char* p1 = argv[1];
    const char* p2 = argv[2];

    if (p1[0] == '-' and p2[0] != '-') {
        std::cout << "less\n";
        return 0;
    }
    if (p1[0] != '-' and p2[0] == '-') {
        std::cout << "greater\n";
        return 0;
    }

    if (p1[0] == '-') p1++;
    if (p2[0] == '-') p2++;

    int len1 = lenn(p1);
    int len2 = lenn(p2);

    if (len1 != len2) {
        if (len1 < len2) {
            if (argv[1][0] == '-') {
                std::cout << "greater\n";
            } else {
                std::cout << "less\n";
            }
        } else {
            if (argv[1][0] == '-') {
                std::cout << "less\n";
            } else {
                std::cout << "greater\n";
            }
        }
        return 0;
    }

    for (int i = 0; i < len1; i++) {
        if (p1[i] != p2[i]) {
            if (p1[i] < p2[i]) {
                if (argv[1][0] == '-') {
                    std::cout << "greater\n";
                } else {
                    std::cout << "less\n";
                }
            } else {
                if (argv[1][0] == '-') {
                    std::cout << "less\n";
                } else {
                    std::cout << "greater\n";
                }
            }
            return 0;
        }
    }

    p1 += len1;
    p2 += len2;

    if (p1[0] == '.') p1++;
    if (p2[0] == '.') p2++;

    int i = 0;
    while (p1[i] != '\0' or p2[i] != '\0') {
        char c1 = (p1[i] != '\0') ? p1[i] : '0';
        char c2 = (p2[i] != '\0') ? p2[i] : '0';

        if (c1 != c2) {
            if (c1 < c2) {
                if (argv[1][0] == '-') {
                    std::cout << "greater\n";
                } else {
                    std::cout << "less\n";
                }
            } else {
                if (argv[1][0] == '-') {
                    std::cout << "less\n";
                } else {
                    std::cout << "greater\n";
                }
            }
            return 0;
        }
        i++;
    }
    std::cout << "equal\n";
    return 0;
}
