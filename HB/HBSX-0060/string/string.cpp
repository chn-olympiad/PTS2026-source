#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int C, T; cin >> C >> T; while(T--) {
        int n, k; cin >> n >> k;
        string s; cin >> s; s = ' ' + s;
        bool fd = 0;
        for(int siz = n;siz <= 15 && !fd;siz++) {
            for(int i = 0;i < (1 << siz);i++) {
                string t = " "; 
                for(int j = 0;j < siz;j++)
                    if((i >> j) & 1) t += "1"; else t += "0";
                bool f = 0;
                for(int j = 1;j + n - 1 <= siz;j++)
                    if(t.substr(j, n) == s.substr(1, n)) { f = 1; break; }
                if(!f) continue; int sum = 0;
                for(int j = 1;j <= siz;j++) {
                    string q = " ";
                    for(int K = j;K <= siz;K++) {
                        q += t[K];
                        if(q < s) sum++;
                    }
                } if(sum == k) { cout << t.substr(1, siz) << endl; fd = 1; break; }
            }
        } if(!fd) cout << "Impossible" << endl;
    }
    return 0;
}