#include<bits/stdc++.h>

using namespace std;

int c, t, n, k,  a[205];
string s, s2;
map<string, bool> mp;
set<string> st;

void P(int x, int m){
    if(x > m){
        string s3 = "";
        for(int l = 0; l <= m; l++){

        }
        return;
    }
    P(x + 1, m);
}

void F(int x){
    if(x > n){
        if(s2 < s) mp[s2] = 1;
        return;
    }
    F(x + 1);
    if(s2[x] == '1'){
        s2[x] = '0', F(x + 1), s2[x] = '1';
    }
}

int main(){
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c;
    for(int i = 1; i <= 200; i++){
        int cnt = 0;
        for(int s = 0; s < i; cnt++){
            for(int j = 1; s + j <= i; s += j, j++){
            }
        }
        a[i] = cnt;
    }
    for(cin >> t; t; t--) {
        cin >> n >> k >> s;
        s = ' ' + s, s2 = s;
        // if(n <= 15){
        //     F(1);
        //     continue;
        // }
        int fb = 1, fc = 1;
        for(int i = 1; i <= n; i++){
            if(s[i] == '1') fb = 0;
            if(s[i] == '0') fc = 0;
        }
        if(fb == 1){
            int x = n * (n + 1) / 2 - 1;
            if(x > k){
                cout  << "Impossible\n";
                continue;
            }
            string ans = s;
            int c = k - x;
            if(x < k){
                int p = 1, w = 1e9;
                for(int i = 0; i <= 10; i++){
                    int z = ((c / (n - 1)) - i) * (n - 1);
                    if(w > a[c - z]){
                        p = i, w = a[c - z];
                    }
                }
                int z = ((c / (n - 1)) - p) * (n - 1);
                for(int i = 1; i <= c / (n - 1); i++, ans += '0'){
                }
                int cnt = 0;
                for(int s = 0; s < c - z; ans += '1', cnt++){
                    for(int j = 1; s + j <= c % z; ans += '0', s += j, j++){
                    }
                }
            }
            for(int i = 1; i < ans.size(); i++){
                cout << ans[i];
            }
            cout << '\n';
            continue;
        }
    }
    return 0;
}
