#include<bits/stdc++.h>
using namespace std;
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 310;
int n, m, C, T, a[N], b[N];
vector<int> v, vv;
bool fl = 0;
bool check(){
    deque<int> q;
    rep(i, 1, n)q.push_back(a[i]);
    for(auto i : v){
        if(i == 1){
            int u1 = q.front();
            q.pop_front();
            int u2 = q.front();
            q.pop_front();
            q.push_back(u1 ^ u2);
        }else{
            int u1 = q.back();
            q.pop_back();
            int u2 = q.back();
            q.pop_back();
            q.push_front(u1 ^ u2);
        }
    }
    int j = 1;
    for(auto i = q.begin(); i != q.end(); i ++, j ++){
        if(*i != b[j])return 0;
    }
    return 1;
}
void dfs(int x){
    if(fl)return;
    if(x == n - m + 1){
        if(check()){
            fl = 1;
            vv = v;
        }
        return;
    }
    v.push_back(1);
    dfs(x + 1);
    v.pop_back();
    v.push_back(2);
    dfs(x + 1);
    v.pop_back();
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> C >> T;
    while(T --){
        cin >> n >> m;
        int s = 0;
        rep(i, 1, n)cin >> a[i], s ^= a[i];
        rep(i, 1, m)cin >> b[i];
        if(C >= 1 && C <= 2){
            fl = 0;
            dfs(1);
            if(fl){
                cout << "Yes\n";
                for(auto i : vv)cout << i << ' ';
                cout << '\n';
            }else{
                cout << "No\n";
            }
        }else if(C == 3){
            if(s == b[1]){
                cout << "Yes\n";
                rep(i, 1, n - m)cout << "1 ";
                cout << '\n';
            }else{
                cout << "No\n";
            }
        }else{
            cout << "No\n";
        }
    }
    return 0;
}