#include<bits/stdc++.h>
using namespace std;
const int N = 251;
int c, t, n, m, a[N], b[N];
deque<int> dq;
void solve(){
    for(int ds=0;ds<(1<<n-m);++ds){
        dq.clear();
        for(int i=1;i<=n;++i) dq.push_back(a[i]);
        int ui = ds;
        for(int i=1;i<=n-m;++i){
            if (ui & 1) {
                int x = dq.back();
                dq.pop_back();
                int y = dq.back();
                dq.pop_back();
                dq.push_front(x^y);
            } else {
                int x = dq.front();
                dq.pop_front();
                int y = dq.front();
                dq.pop_front();
                dq.push_back(x^y);
            }
            ui >>= 1;
        }
        bool co = true;
        for(int i=1;i<=m;++i) if (dq[i-1] != b[i]) {co = false; break;}
        if (co) {
            cout << "Yes\n";
            int ui = ds;
            for(int i=1;i<=n-m;++i){
                cout << (ui & 1) + 1 << ' ';
                ui >>= 1;
            }
            cout << '\n';
            return;
        }
    }
    cout << "No\n";
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];
        if (c<=2){
            solve();
        } else if (m==1){
            int sum = 0;
            for(int i=1;i<=n;++i) sum ^= a[i];
            if (sum == b[1]){
                cout << "Yes\n";
                for(int i=1;i<=n-m;++i) cout << "1 ";
                cout << '\n';
            } else cout << "No\n";
        }
    }
    return 0;
}