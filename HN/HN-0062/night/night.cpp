#include<bits/stdc++.h>

using namespace std;

int c, t, n, m, fl, a[255], b[255], w[255];
deque<int> q, q2;

bool C(){
    q.clear();
    string st = "";
    for(int i = 1; i <= n; i++){
        q.push_back(a[i]);
    }
    for(int i = 1; i <= n - m; i++){
        int s = 0;
        if(w[i] == 1) {
            s = *q.begin(), q.pop_front();
            s ^= *q.begin(), q.pop_front();
            q.push_back(s);
        } else {
            s = *q.rbegin(), q.pop_back();
            s ^= *q.rbegin(), q.pop_back();
            q.push_front(s);
        }
    }

    int l = m;
    for(; !q.empty(); l--, q.pop_back()){
        if(q.back() != b[l]) return 0;
    }
    return 1;
}

void dfs(int x){
    if(fl) return;
    if(x > n - m){
        if(C()){
            fl = 1;
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++){
                cout << w[i] << ' ';
            }
            cout << '\n';
        }
        return;
    }
    w[x] = 1, dfs(x + 1);
    w[x] = 2, dfs(x + 1);
    w[x] = 1;
}

int main(){
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c;
    for(cin >> t; t; t--){
        cin >> n >> m;
        int sa = 1;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
        }
        for(int i = 1; i <= m; i++){
            cin >> b[i];
            if(b[i] != a[i]) sa = 0;
        }
        if(sa && m == n){
            cout << "Yes\n\n";
            continue;
        }
        if(n <= 16){
            fl = 0;
            dfs(1);
            if(!fl) cout << "No\n";
            continue;
        }
    }
    return 0;
}
