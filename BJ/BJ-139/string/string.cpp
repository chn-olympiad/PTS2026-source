#include <bits/stdc++.h>
using namespace std;

int n, k;
bool a[16], p[16];

bool check(int l){
    int cnt = 0;
    bool st = 0;
    for (int i = 1; i <= l; i++)
        for (int j = i; j <= l; j++){
            int len = j - i + 1;
            int flag = 0;
            for (int k = 0; k < min(len, n); k++)
                if (a[1 + k] < p[i + k]){
                    flag = -1;
                    break;
                }
                else if (a[1 + k] > p[i + k]){
                    flag = 1;
                    break;
                }
            if (flag == 0)
                flag = (n <= len ? -1 : 1), st |= (n == len);
            cnt += flag == 1;
        }
    return (cnt == k) && st;
}

void solve(){
    cin >> n >> k;
    string s;
    cin >> s;
    for (int i = 1; i <= n; i++)
        a[i] = s[i - 1] - '0';
    for (int l = 1; l <= 15; l++){
        for (int j = 0; j < (1 << l); j++){
            for (int k = 1; k <= l; k++)
                p[k] = j & (1 << (k - 1));
            if (check(l)){
                for (int k = 1; k <= l; k++)
                    cout << p[k];
                cout << endl;
                return;
            }
        }
    }
    cout << "Impossible" << endl;
}

int ANS;
char ans[5005], now[5005];

void dfs(int cnt, int p, int k){
    if (cnt > ANS)
        return;
    if (k == 0){
        for (int i = 0; i < cnt; i++)
            ans[i] = now[i];
        ANS = cnt;
    }
    if (k >= p){
        now[cnt] = '0';
        dfs(cnt + 1, min(p + 1, n - 1), k - p);
    }
    now[cnt] = '1', dfs(cnt + 1, 1, k);
}

void solve2(){
    cin >> n >> k;
    string s;
    ANS = INT_MAX;
    cin >> s;
    if (n * (n + 1) / 2 - 1 > k){
        cout << "Impossible" << endl;
        return;
    }
    k -= n * (n + 1) / 2 - 1;
    int p = n - 1;
    while (k >= n * (n - 1) / 2)
        k -= n - 1, s += '0';
    if (k){
        dfs(0, n - 1, k);
        for (int i = 0; i < ANS; i++)
            s += ans[i];
    }
    cout << s << endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    if (c == 5 || c== 4 || c== 6)
        while (t--)
            solve2();
    else
        while (t--)
            solve();
    return 0;
}
