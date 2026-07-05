#include<fstream>
#include<iostream>
std::ifstream fin("string.in");
std::ofstream fout("string.out");

int c, t; int n, k; std::string s;
std::string ans1, ans2;

void sol1() {
    ans1 = "", ans2 = "";
    int len = n; if (n*(n+1)/2-1 > k) {fout << "Impossible" <<"\n"; return;}
    while ((len-n)*(n-1) + n*(n+1)/2-1 <= k) {
        len++;
    }
    len--;
    int copy = k;
    k -= (len-n)*(n-1) + n*(n+1)/2-1;
    for (int i = 1; i <= len; ++i) {
        ans1 += '0'; if (i!=len) ans2 += '0';
    }
    int tt = len-1;
    copy -= (tt-n)*(n-1) + n*(n+1)/2-1;
    while (copy) {
        ans2 += '1';
        int len = 0;
        while (len*(len+1)/2 <= copy) {
            len++;
        }
        len--;
        copy -= len*(len+1)/2;
        for (int i = 1; i <= len; ++i) {
            ans2 += '0';
        }
    }
    while (k) {
        ans1 += '1';
        int len = 0;
        while (len*(len+1)/2 <= k) {
            len++;
        }
        len--;
        k -= len*(len+1)/2;
        for (int i = 1; i <= len; ++i) {
            ans1 += '0';
        }
    }
    if (ans1.size() > ans2.size() && tt >= n) fout << ans2 <<"\n";
    else fout << ans1 <<"\n";
}

void solve() {
    fin >> n >> k; fin >> s;
    //if (c >= 4 && c <= 6) {
        sol1();
    //}
}

int main() {
    fin >> c >> t;
    while (t --> 0) {
        solve();
    }
}