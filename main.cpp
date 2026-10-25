#include <iostream>
#include <vector>
 

int main(int argc, char* argv[]) {
    int n = 0;

    for (int i = 0; argv[1][i] != '\0'; ++i){
        n = n*10 + (argv[1][i] - '0');
    }



    double* t1 = new double[n];
    double* t2 = new double[n];

    for (int i = 0; i<n; i++){
        std::cin >> t1[i];
    }

    for (int i = 0; i<n; i++){
        std::cin >> t2[i];
    }

    std::cout << "77263" << "\n";

    double answer = 0;
    for (int i =0; i<n; i++){
        answer += t1[i]*t2[i];

    }

    std::cout << answer << "\n";

    delete[] t1;
    delete[] t2;

    return 0;
}