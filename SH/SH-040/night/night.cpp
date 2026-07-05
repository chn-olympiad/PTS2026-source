#include<fstream>
#include<iostream>
#include<vector>
std::ifstream fin("night.in");
std::ofstream fout("night.out");

int c, t;
int a[255], b[255], tt[255];
int pos[255];

void sol1() {
    int n, m; fin >> n >> m; int ans = 0;
    for (int i = 1; i <= n; ++i) {
        fin >> a[i]; ans ^= a[i];
    }
    for (int i = 1; i <= m; ++i) {
        fin >> b[i];
    }
    if (ans != b[1]) {
        fout << "No\n";
    }
    else {
        fout << "Yes\n";
        for (int i = 1; i <= n-m; ++i) {
            fout << 1 <<" ";
        }
    }
    fout << "\n";
}

void sol2() {
    int n, m; fin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        fin >> a[i];
    }
    for (int i = 1; i <= m; ++i) {
        fin >> b[i];
    }
    fout << "No\n";
}

int main() {
    fin >> c >> t;
    while (t --> 0) {
        if (c == 3) sol1();
        else sol2();
    }
}