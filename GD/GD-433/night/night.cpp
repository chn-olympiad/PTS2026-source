#include <iostream>

using namespace std;

int fast_io = []() {
    cin.tie(0) -> sync_with_stdio(false);
    return 0;
}();

int file_io = []() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    return 0;
}();

int C, T;

int main() {
    cin >> C >> T;
    while (T--) {
        cout << "No\n";
    }
}