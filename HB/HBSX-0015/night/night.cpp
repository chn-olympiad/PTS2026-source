#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1e5+5;

int n, m;
int a[maxn];
int b[maxn];

void Main(int _c){
    cin >> n >> m;
    for(int i = 1;i <= n;i++) cin >> a[i];
    for(int i = 1;i <= m;i++) cin >> b[i];
    if(n == m){
        for(int i = 1;i <= n;i++){
            if(a[i] != b[i]){
                cout << "No\n";
                return ;
            }
        }
        cout << "Yes\n";
        cout << "\n";
        return ;
    }
    if(n <= 16){
        for(int i = 0;i < (1 << n - m);i++){
            static int dq[maxn << 2];
            int l = n + 1, r = n;
            for(int j = 1;j <= n;j++) dq[++r] = a[j];
            for(int j = 0;j < n - m;j++){
                if(!(i >> j & 1)){
                    int u = dq[l]; l ++;
                    int v = dq[l]; l ++;
                    dq[++r] = u ^ v;
                }
                else{
                    int u = dq[r]; r --;
                    int v = dq[r]; r --;
                    dq[--l] = u ^ v;
                }
            }
            bool flag = 0;
            for(int j = l;j <= r;j++){
                if(dq[j] == b[j - l + 1]) continue;
                else{
                    flag = 1;
                    break;
                }
            }
            if(flag) continue;
            cout << "Yes\n";
            for(int j = 0;j < n - m;j++){
                cout << (i >> j & 1) + 1 << ' ';
            }
            cout << '\n';
            return ;
        }
        cout << "No\n";
    }
    else if(m == 1){
        int sum = 0;
        for(int i = 1;i <= n;i++) sum ^= a[i];
        if(sum == b[1]){
            cout << "Yes\n";
            for(int i = 1;i <= n - m;i++){
                cout << 1;
            }
            cout << '\n';
        }
        else cout << "No\n";
        return ;
    }
    else{
        cout << "No\n";
    }
}

int main(){
    int _c, T;
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> _c >> T;
    while(T--) Main(_c);
}

// 12