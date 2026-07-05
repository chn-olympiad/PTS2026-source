#include <bits/stdc++.h>
using namespace std;
const int N = 300;
int a[N],b[N];
bool check(int* now , int x){
    for(int i = 1;i <= x;i ++){
        if(i <= 3 && *(now + i) != 1)return false;
        else if(i > 3 && *(now + i) & 1)return false;
    }
    return true;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin >> c >> t;
    while(t --){
        int n,m;
        cin >> n >> m;
        for(int i = 1;i <= n;i ++)cin >> a[i];
        for(int i = 1;i <= m;i ++)cin >> b[i];
        if(m == 1){
            int s = 0;
            for(int i = 1;i <= n;i ++)s ^= a[i];
            if(s == b[1]){
                cout << "Yes" << "\n";
                for(int i = 1;i <= n - m;i ++)cout << "1" << "\n";
            }
            else cout << "No" << "\n";
        }
        if(n >= 3 && m >= 3 && check(a , n) && check(b , m)){
            if(n - m % 3 != 0)cout << "No" << "\n";
            else{
                int k = n;
                for(int i = 1;i <= (n - m) / 3;i ++){
                    a[k - 3] = (a[k] ^ a[k - 1] ^ a[k - 2] ^ a[k - 3]);
                    k -= 3;
                }
                bool flag = true;
                for(int i = 1;i <= m;i ++){
                    if(a[i] != b[i])flag = false;
                }
                if(flag){
                    for(int i = 1;i <= (n - m) / 3;i ++){
                        cout << "2 2 1 ";
                    }cout << "\n";
                }
            }
        }
    }
    return 0;
}