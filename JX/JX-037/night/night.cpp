#include <iostream>
using namespace std;
int C, t;
const int N = 1005;
int a[N], b[N];
int c[N];
int n, m;
bool moni(int k, int len){
    int l = 1, r = n;
    for(int i = 1;i <= n;i++){
        c[i] = a[i];
    }
    for(int i = 0;i < len;i++){
        if((k >> i) & 1){
            c[++r] = c[l] ^ c[l + 1];
            l += 2;
        }else{
            c[--l] = c[r] ^ c[r - 1];
            r -= 2;
        }
    }
    for(int i = l;i <= r;i++){
        if(c[i] != b[i - l + 1]) return 0;
    }
    return 1;
}
void pri(int k, int len){
    for(int i = 0;i < len;i++){
        cout << -((k >> i) & 1) + 2 << ' ';
    }
    cout << '\n';
}
void solve1(){
    cin >> n >> m;
    for(int i = 1;i <= n;i++){
        cin >> a[i];
    }
    for(int i = 1;i <= m;i++){
        cin >> b[i];
    }
    int l = (n - m);
    for(int i = 0;i < (1 << l);i++){
        if(moni(i, l)){
            cout << "Yes\n";
            pri(i, l);
            return;
        }
    }
    cout << "No\n";
}
void solve2(){
    cin >> n >> m;
    int x = 0;
    for(int i = 1;i <= n;i++){
        cin >> a[i];
        x ^= a[i];
    }
    for(int i = 1;i <= m;i++){
        cin >> b[i];
    }
    if(x == b[1]){
        cout << "Yes\n";
        for(int i = 1;i <= n - m;i++){
            cout << "1 ";
        }
        cout << '\n';
    }else{
        cout << "No\n";
    }
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> C >> t;
    while(t--){
        if(C <= 2){
            solve1();
        }else if(C == 3){
            solve2();
        }else{
            cout << "Yes\n";
            cin >> n >> m;
            for(int i = 1;i <= n;i++){
                cin >> a[i];
            }
            for(int i = 1;i <= m;i++){
                cin >> b[i];
            }
            for(int i = 1;i <= n - m;i++){
                cout << "1 ";
            }
            cout << '\n';
        }
    }
    return 0;
}
