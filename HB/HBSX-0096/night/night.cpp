#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5e3 + 10, M = N << 1, mod = 998244353;

int qpow(int x, int d){
    int res = 1;
    while(d){
        if(d & 1){
            res = (res * x) % mod;
        }
        x = (x * x) % mod;
        d >>= 1;
    }
    return res;
}

int c, T;
int n, m;
int a[N], b[N], ans[N];
deque<int> dq, dq1;
deque<int> path[N], idx;
bool flag;
int con;

void dfs(int now, int dep){
    if(flag) return;
    if(now == dep) {
        for(int i=0;i<m;i++){
            if(dq[i] != b[i+1]) {
                return;
            }
        }
        flag = 1;
        cout << "Yes\n";
        for(int i=1;i<=n-m;i++){
            cout << ans[i] << " ";
        }
        // cout << "\npath : \n";
        // for(int i=1;i<=n-m;i++){
        //     for(int p : path[i]){
        //         cout << p << " ";
        //     }
        //     cout << "\n";
        // }
        cout << "\n";
        return;
    }
    int t1, t2;

    t1 = dq.front();
    dq.pop_front();
    t2=dq.front();
    dq.pop_front();

    ans[now+1] = 1;
    dq.push_back(t1 ^ t2);
    path[now+1] = dq;

    dfs(now + 1, dep);

    dq.push_front(t2);
    dq.push_front(t1);
    dq.pop_back();

    t1 = dq.back();
    dq.pop_back();
    t2=dq.back();
    dq.pop_back();

    ans[now+1] = 2;
    dq.push_front(t1 ^ t2);
    path[now+1] = dq;

    dfs(now + 1, dep);

    dq.push_back(t2);
    dq.push_back(t1);
    dq.pop_front();
}

void cond(int con){
    int t1, t2;
    for(int i=n-m;i>=0;i--){
        if((con >> i) == 0){
            t1 = dq1.front();
            dq1.pop_front();
            t2=dq1.front();
            dq1.pop_front();
            dq1.push_back(t1 ^ t2);
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> T;
    while(T --){
        dq.clear();
        flag = 0;
        cin >> n >> m;
        for(int i=1;i<=n;i++){
            cin >> a[i];
            dq.push_back(a[i]);
        }
        for(int i=1;i<=m;i++){
            cin >> b[i];
        }
        if(c == 1 || c == 2){
            dfs(0, n-m);
            if(!flag){
                cout << "No\n";
            }
        }else{
            
        }
    }
    return 0;
}
/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o a night.cpp && ./a'

0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
7 2
3 3 5 6 1 2 8
11 3
*/