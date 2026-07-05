#include <cstdio>
#include <iostream>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
using namespace std;

mt19937_64 rng(chrono::steady_clock().now().time_since_epoch().count());

inline int rand(int l, int r) {
    return (int)(rng() % (r - l + 1)) + l;
}

int main() {
    int T = 20;
    printf("0 %d\n", T);
    int n = 800;
    // int n = rand(2, 100);
    while (T--) {
        printf("%d\n", n);
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = i;

        // A
        // for (int i = 2; i < n; ++i) {
        //     swap(a[i], a[rand(1, i - 1)]);
        // }

        // B
        // for (int i = 2; i < n; ++i) {
        //     swap(a[i], a[rand(1, i - 1)]);
        // }
        // int p = rand(0, n - 1);
        // swap(a[0], a[p]);
        // sort(a.begin(), a.begin() + p, greater<int>());
        // sort(a.begin() + p, a.end());

        for (int i = 1; i < n; ++i) {
            swap(a[i], a[rand(0, i - 1)]);
        }

        for (int x : a)
            printf("%d ", x);
        puts("");
    }
    return 0;
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming gen.cpp -o gen
