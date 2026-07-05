#include <iostream>
using namespace std;

const int N = 205;
int c, T, n, k, ansn, ansx;
int w[N], ans[N];
bool a[N];

void dfs(int x, int kl, int nown, int last){
    if (kl < 0 || nown + kl / (n - 1) >= ansn){
        return;
    }
    // if (kl < 1900){
    //     cout << x << " " << kl << " " << nown << " " << last << "\n";
    // }
    if (kl == 0){
        ansn = nown, ansx = x - 1;
        for (int i = 1; i <= ansx; i++){
            ans[i] = w[i];
        }
        return;
    }
    for (int i = last; i >= 1; i--){
        w[x] = i;
        dfs(x + 1, kl - (i < n ? i * (i + 1) / 2 : n * (n - 1) / 2 + (i - (n - 1)) * (n - 1)), nown + i + 1, i);
    }
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while (T--){
        cin >> n >> k;
        for (int i = 1; i <= n; i++){
            char ch; cin >> ch;
            a[i] = ch - '0';
        }
        if (4 <= c && c <= 6){
            if (n * (n + 1) / 2 - 1 > k){
                cout << "Impossible\n";
                continue;
            }
            ansn = 2e9;
            dfs(1, k, -1, k);
            for (int i = 1; i <= ansx; i++){
                for (int j = 1; j <= ans[i]; j++){
                    cout << 0;
                }
                cout << (i == ansx ? "" : "1");
            }
            cout << "\n";
        }
    }
    return 0;
}