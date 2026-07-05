#include<cmath>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<vector>
#define mp make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
using namespace std;
const int maxn = 250;
const int maxm = 250;
namespace A{
int n , a[maxn + 5] , m , b[maxn + 5] , tmp[maxn + 5];
int ope[maxn + 5] , ans[maxn + 5];
bool flag;
bool check(){
    int l = 100 , r = 100 + n - 1;
    fo(i , l , r)
        tmp[i] = a[i - l + 1];
    fo(i , 1 , n - m){
        if(ope[i] == 1){
            tmp[r + 1] = tmp[l] ^ tmp[l + 1];
            r++ , l++ , l++;
        }
        else{
            tmp[l - 1] = tmp[r] ^ tmp[r - 1];
            l-- , r-- , r--;
        }
    }
    fo(i , l , r)
        if(tmp[i] != b[i - l + 1])
            return false;
    return true;
}
void dfs(int now){
    if(flag) return;
    if(now > n - m){
        if(check()){
            flag =  true;
            fo(i , 1 , n - m)
                ans[i] = ope[i];
        }
        return;
    }
    ope[now] = 1;
    dfs(now + 1);
    ope[now] = 2;
    dfs(now + 1);
}
void solve(){
    cin >> n >> m;
    fo(i , 1 , n) cin >> a[i];
    fo(i , 1 , m) cin >> b[i];
    dfs(1);
    if(flag){
        cout << "Yes\n";
        fo(i , 1 , n - m)
            cout << ans[i] << " ";
        cout << "\n";
    }
    else cout << "No\n";
    flag = false;
}
}
namespace B{
int n , a[maxn + 5] , m , b[maxn + 5];
void solve(){
    cin >> n >> m;
    fo(i , 1 , n) cin >> a[i];
    fo(i , 1 , m) cin >> b[i];
    int sum = 0;
    fo(i , 1 , n) sum ^= a[i];
    if(sum == b[1]){
        cout << "Yes\n";
        fo(i , 1 , n - m)
            cout << "1 ";
        cout << "\n";
    }
    else cout << "No\n";
}
}
int main(){
    freopen("night.in" , "r" , stdin);
    freopen("night.out" , "w" , stdout);
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    int c , T = 1;
    cin >> c >> T;
    if(c <= 2)
        while(T--) A::solve();
    else while(T--) B::solve();
}
