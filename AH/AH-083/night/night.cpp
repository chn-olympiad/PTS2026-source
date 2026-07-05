#include <bits/stdc++.h>
using namespace std;

int c, t;

int n, m;
const int N = 255;
int a[N*3], b[N<<1];
int he, ta;

int step[N<<1], cnt;

void input(){
    cin >> n >> m;
    he = N, ta = N+n;
    cnt = 0;
    for (int i = N; i < N+n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
}

bool check(){
    for (int i = 0; i < m;i ++)
        if (a[he+i]!=b[i])return false;
    return true;
}


bool dfs1(){
    if (ta - he == m){
        return check();
    }
        int x = a[ta-1], y = a[ta-2];
        a[he-1] = x^y;
        ta -= 2, he -= 1;
        if (dfs1()){
            step[cnt++] = 2;
            return true;
        }
        ta += 2, he += 1;
        a[ta-1] = x, a[ta-2] = y;

        x = a[he], y = a[he+1];
        a[ta] = x^y;
        he += 2, ta += 1;
        if (dfs1()){
            step[cnt++] = 1;
            return true;
        }
        he -= 2, ta -= 1;
        a[he] = x, a[he+1] = y;
    return false;
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    cin >> c >> t;
    while (t--){
        input();
        int xor1 = 0, xor2 = 0;
        for (int i = he; i < ta; i++){
            xor1 ^= a[i];
        }
        if (m == 1){
            if (xor == b[0]){
                cout << "Yes\n";
                for (int i=0; i < n - 1; i++) cout << "1 ";
                cout << '\n';
            }
            else cout >> "No\n";
            continue;
        }
        for (int i = 0; i < m; i++){
            xor2 ^= b[i];
        }
        if (xor1 != xor2) {
                cout << "No\n";
                continue;
            }
        // if (c >= 7 && c <= 11)
        {
            if (dfs1()){
                cout << "Yes\n";
            while (cnt > 0){
                cnt--;
                cout << step[cnt] << ' ';
            }
            cout << '\n';}
            else cout << "No\n";
        }
    }
}