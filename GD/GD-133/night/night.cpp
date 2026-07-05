#include<bits/stdc++.h>
using namespace std;
// #define int long long
// #define DEBUG
#define rep(i, a, b) for(int i = (a) ; i <= (b) ; i++)
void read(int &x){
    int f = 1;
    x = 0;
    char ch = getchar();
    while(ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while(ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
    x *= f;
}
int a[2000000 + 10], b[2000000 + 10];
int n, m;
vector<int> ans;
bool dfs(deque<int> dq){
    if(dq.size() == m){
        rep(i, 1, m){
            if(b[i] != dq.front())
                return false;
            dq.pop_front();
        }
        return true;
    }
    int x = dq.front();
    dq.pop_front();
    int y = dq.front();
    dq.pop_front();
    dq.push_back(x ^ y);
    ans.push_back(1);
    if(dfs(dq)) return true;
    ans.pop_back();
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    x = dq.back();
    dq.pop_back();
    y = dq.back();
    dq.pop_back();
    dq.push_front(x ^ y);
    ans.push_back(2);
    if(dfs(dq)) return true;
    ans.pop_back();
    return false;
}
void solve(){
    read(n), read(m);
    deque<int> dq;
    rep(i, 1, n){
        int x;
        read(x);
        dq.push_back(x);
    }
    ans.clear();
    rep(i, 1, m)
        read(b[i]);
    if(dfs(dq)){
        puts("Yes");
        for(auto x : ans)
            printf("%d ", x);
        putchar('\n');
    }
    else 
        puts("No");
}
signed main(){
    #ifndef DEBUG
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    #endif 
    int c, t;
    read(c), read(t);
    while(t--)
        solve();
    return 0;
}