#include<bits/stdc++.h>
using namespace std;
auto IN = freopen("string.in", "r", stdin);
auto OUT = freopen("string.out", "w", stdout);
const int N = 205;
int SID, t, n, k;
string s;
bool check(string t){
    bool e = false;
    int sum = 0;
    for(int i = 0; i < t.size(); i ++){
        for(int j = 1; j <= t.size() - i; j ++){
            if(t.substr(i, j) < s){
                sum ++;
            }
            if(j == s.size() && t.substr(i, j) == s){
                e = true;
            }
        }
    }
    return e && (sum == k);
}
void solve13(){
    int ma = 1 << 15;
    string ans = "Impossible";
    for(int now = 0; now < ma; now ++){
        string t = "";
        for(int i = 0; i < 15; i ++){
            t.push_back((now >> i & 1) ? '1' : '0');
            if(ans[0] != 'I' && i + 1 > ans.size()){
                break;
            }
            if(i >= __lg(now) && check(t)){
                if(ans[0] == 'I' || t.size() < ans.size()){
                    ans = t;
                }
            }
        }
    }
    cout << ans << "\n";
    return;
}
bitset<2005> f[2005][55], f2[2005][55];
bitset<2005> g[2005][55];
char h[2005][55][2005];
void solve46(){
    if(n == 1){
        cout << "Impossible\n";
        return;
    }
    int K = k;
    for(int i = 0; i < 2005; i ++){
        for(int j = 0; j < 55; j ++){
            f[i][j] &= 0;
        }
    }
    f[0][0][0] = true;
    int pi = 0, pj;
    for(int i = 0; i <= 2000; i ++){
        bool E = false;
        for(int j = 0; j <= n - 2; j ++){
            for(int k = 0; k <= K; k ++){
                if(f[i][j][k]){
                    E = true;
                    if(i >= n && k == K){
                        pi = i, pj = j;
                        break;
                    }
                    if(k + j + 1 <= K){
                        f[i + 1][min(j + 1, n - 2)][k + j + 1] = true;
                        g[i + 1][min(j + 1, n - 2)][k + j + 1] = true;
                        h[i + 1][min(j + 1, n - 2)][k + j + 1] = j;
                    }
                    if(i > n){
                        f[i + 1][0][k] = true;
                        g[i + 1][0][k] = false;
                        h[i + 1][0][k] = j;
                    }
                }
            }
            if(pi){
                break;
            }
        }
        if(!E || pi){
            break;
        }
    }
    if(pi == 0){
        cout << "Impossible\n";
        return;
    }
    int i = pi, j = pj, k = K;
    string t;
    while(i){
        if(g[i][j][k]){
            t.push_back('0');
            int tmp = h[i][j][k];
            i --;
            j = tmp;
            k -= j + 1;
        }
        else{
            t.push_back('1');
            int tmp = h[i][j][k];
            i --;
            j = tmp;
        }
    }
    reverse(t.begin(), t.end());
    cout << t << "\n";
    return;
}
void solve79(){
    int K = k;
    for(int i = 0; i < 2005; i ++){
        for(int j = 0; j < 55; j ++){
            f[i][j] &= 0;
        }
    }
    f[0][0][0] = true;
    f2[0][0][0] = false;
    int pi = 0, pj;
    auto gets = [](int i, int j, int k, int laj, bool t, bool ch){
        if(t){
            if(!f[i][j][k]){
                f[i][j][k] = f2[i][j][k] = true;
                g[i][j][k] = ch;
                h[i][j][k] = laj;
            }
        }
        else if(!f[i][j][k]){
            f[i][j][k] = true, f2[i][j][k] = false;
            g[i][j][k] = ch;
            h[i][j][k] = laj;
        }
    };
    for(int i = 0; i <= 2000; i ++){
        bool E = false;
        for(int j = 0; j <= n - 1 && j <= i; j ++){
            for(int k = 0; k <= K; k ++){
                if(f[i][j][k]){
                    E = true;
                    if(k == K && f2[i][j][k]){
                        pi = i, pj = j;
                        break;
                    }
                    // choose 0
                    if(k + i + 1 <= K){
                        gets(i + 1, 0, k + i + 1, j, f2[i][j][k], false);
                    }
                    // choose 1
                    int tmp = min(n - 1, j + 1);
                    if(j < n - 1){
                        tmp += i - j;
                    }
                    // printf("### %d %d %d\n", i + 1, min(j + 1, n - 1), k + tmp);
                    if(k + tmp <= K){
                        gets(i + 1, min(j + 1, n - 1), k + tmp, j, f2[i][j][k] | (j + 1 == n), true);
                    }
                }
            }
            if(pi){
                break;
            }
        }
        if(!E || pi){
            break;
        }
    }
    if(pi == 0){
        cout << "Impossible\n";
        return;
    }
    int i = pi, j = pj, k = K;
    string t;
    while(i){
        if(g[i][j][k]){
            t.push_back('1');
            int tmp = h[i][j][k];
            i --;
            j = tmp;
            tmp = min(n - 1, j + 1);
            if(j < n - 1){
                tmp += i - j;
            }
            k -= tmp;
        }
        else{
            t.push_back('0');
            int tmp = h[i][j][k];
            i --;
            j = tmp;
            k -= i + 1;
        }
    }
    cout << t << "\n";
    return;
}
int main(){
    cin >> SID >> t;
    while(t --){
        cin >> n >> k;
        cin >> s;
        if(SID <= 3){
            solve13();
        }
        else if(SID >= 4 && SID <= 6){
            solve46();
        }
        else if(SID >= 7 && SID <= 9){
            solve79();
        }
    }
    return 0;
}