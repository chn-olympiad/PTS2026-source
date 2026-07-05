#include <bits/stdc++.h>
using namespace std;
int main() {
    ifstream inf("string.in");
    ifstream ouf("string.out");
    ifstream ans("string.ans");
    int c, T;
    inf >> c >> T;
    bool dif = false;
    for(int tt = 1; tt <= T; tt++) {
        int n, k; string S;
        inf >> n >> k >> S;
        string s1, s2;
        ouf >> s1, ans >> s2;
        if(s1 == "Impossible") {
            if(s2 == "Impossible") {
                continue ;
            }
            cerr << "wa, jury find an answer but participant does not in #" << tt << ".\n", exit(1);
        }
        int len1 = s1.size(), len2 = s2.size();
        for(int i = 0; i < len1; i++) if(s1[i] != '0' && s1[i] != '1') {
            cerr << "wa, incorrect format in #" << tt << ".\n", exit(1);
        }
        int now = 0; bool fl = false;
        for(int i = 0; i < len1; i++) {
            for(int j = i, k = 0; j < len1 && k < n; j++, k++) {
                // cerr << i << ' ' << j << ' ' << k << ' ' << s1[j] << ' ' << S[k] << '\n';
                if(s1[j] < S[k]) {
                    now += len1 - j;
                    break ;
                    // cerr << "upd " << len1 - j << '\n';
                }
                else if(s1[j] > S[k]) break ;
                else {
                    // cerr << "test " << k << ' ' << n - 1 << '\n';
                    if(k == n - 1) {
                        fl = true; break ;
                    }
                    now++;
                    // cerr << "upd " << 1 << '\n';
                }
            }
            // cerr << i << ' ' << now << '\n';
        }
        if(!fl) {
            cerr << "wa, not a subtring in #" << tt << ".\n", exit(1);
        }
        if(now ^ k) {
            cerr << "wa, k = " << now << ", excepted " << k << " in #" << tt << ".\n", exit(1);
        }
        if(s2 == "Impossible" || len1 < len2) {
            cerr << "fail, participant find a better answer in #" << tt << ".\n", exit(2);
        }
        if(len1 > len2) {
            cerr << "wa, jury find a better answer in #" << tt << ".\n", exit(2);
        }
        if(s1 != s2) dif = true;
    }
    if(dif) {
        cerr << "ok, string diff but correct.\n", exit(0);
    }
    else {
        cerr << "ok, no diff.\n", exit(0);
    }
    return 0;
}