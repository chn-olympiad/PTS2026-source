#include<bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 20 + 5;

int cc, tt;
int n, m;
int a[N], b[N], ans[N];
void solve(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    int all = 1 << (n - m);
    for(int S = 0; S < all; S++){
        for(int i = 1; i <= n - m; i++){
            if((S >> i) & 1) ans[i] = 1;
            else ans[i] = 2;
        }
        deque<int>q;
        for(int i = 1; i <= n; i++) q.push_back(a[i]);
        for(int i = 1; i <= n - m; i++){
            if(ans[i] = 1){
                int a = q.front(); q.pop_front();
                int b = q.front(); q.pop_front();
                q.push_back(a ^ b);
            }
            else{
                int a = q.back(); q.pop_back();
                int b = q.back(); q.pop_back();
                q.push_front(a ^ b);
            }
        }

        bool flag = 1;
        for(int i = 1; i <= m; i++){
            if(b[i] != q.front()) flag = 0;
            q.pop_front();
        }


        if(flag){
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++){
                cout << ans[i];
            }
            cout << '\n';
            return;
        }

    }
    cout << "No\n\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> cc >> tt;
    while(tt--) solve();
   
    //cout << 1.0 * clock() / CLOCKS_PER_SEC << 's' << endl;
    return 0;
}