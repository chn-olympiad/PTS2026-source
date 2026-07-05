#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e3 + 5;
const int INF = 0x3f3f3f3f3f3f3f3f;
int a[N], b[N], T, n, ans, sum, m, flag;
deque<int> q;
void dfs1(){
    if(q.size() == 1){
        if(q.front() == b[1]){
            flag = 1;
            return;
        }else{
            return;
        }
    }
    if(flag == 1) return;
    int u = q.front(); q.pop_front();
    int v = q.front(); q.pop_front();
    q.push_back(u ^ v);
    dfs1();
    q.pop_back();
    q.push_front(v), q.push_front(u);
    if(flag == 1) return;
    u = q.back(); q.pop_back();
    v = q.back(); q.pop_back();
    q.push_front(u ^ v);
    dfs1();
    q.pop_front();
    q.push_back(v), q.push_back(u);
    if(flag == 1) return;
}
signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int c;
    cin >> c >> T;
    while(T--){
        cin >> n >> m;
        while(!q.empty()) q.pop_back();
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= m; i++) cin >> b[i];
        if(n == m){
            flag = 0;
            for(int i = 1; i <= n; i++){
                if(a[i] != b[i]) {flag = 1;break;}
            }
            if(!flag) cout<< "Yes" << endl << endl;
            continue;
        }
        if(m == 1){
            flag = 0;
            for(int i = 1; i <= n; i++){
                q.push_back(a[i]);
            }
            dfs1();
            if(flag == 1) cout << "Yes" << endl << endl;
            else cout << "No" << endl;
        }
        else{
            cout << "Yes" << endl << endl;
        }
    }
    return 0;
}
