#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
const int N = 310;
#define pb push_back
int c, t, n, m, a[N], b[N];
namespace Sub1{
    int fl = 0;
    void dfs(vector<int> A, int stp, vector<int> stk){ 
        if(stp == n - m){
            if(fl) return;
            int f = 0;
            for(int i = 0; i < A.size(); ++i) f |= (A[i] != b[i + 1]);
            if(!f && !fl){
                cout << "Yes" << '\n';
                for(auto k : stk) cout << k << ' ';
                cout << '\n';
                fl = 1;
            }
            return;
        }
        vector<int> cp;
        for(int i = 0; i < A.size(); ++i) cp.pb(A[i]);
        vector<int> cc;
        for(int i = 2; i < A.size(); ++i) cc.pb(A[i]);
        cc.pb(A[0] ^ A[1]);
        stk.pb(1);
        dfs(cc, stp + 1, stk);
        stk.pop_back();
        int k = (int)cp.size();
        vector<int> cb;
        cb.pb(cp[k - 1] ^ cp[k - 2]);
        for(int i = 0; i < k - 2; ++i) cb.pb(cp[i]);
        stk.pb(2);
        dfs(cb, stp + 1, stk);
        stk.pop_back();
    }
    void Main(){
        vector<int> A, B;
        cin >> n >> m;
        fl = 0;
        for(int i = 1; i <= n; ++i) cin >> a[i], A.pb(a[i]);
        for(int i = 1; i <= m; ++i) cin >> b[i];
        vector<int> s;
        dfs(A, 0, s);
        if(!fl) cout << "No" << '\n';
    }
}
namespace Sub2{
    void Main(){
        cin >> n >> m;
        int xs = 0;
        for(int i = 1; i <= n; ++i) cin >> a[i], xs ^= a[i];
        for(int i = 1; i <= m; ++i) cin >> b[i];
        int k = b[1];
        if(xs == k){
            cout << "Yes" << '\n';
            for(int i = 1; i <= n - m; ++i) cout << 1 << ' ';             
            cout << '\n';
        }
        else cout << "No" << '\n';
    }
}
void solve(){
    if(c >= 0 && c <= 2) Sub1 :: Main();
    if(c == 3) Sub2 :: Main();
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> c >> t;
    while(t--) solve();

    return 0;
}