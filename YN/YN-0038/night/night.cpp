#include<bits/stdc++.h>
using namespace std;
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i >= (b); --i)
using LL = long long;
const int INF = 1E9, NN = 250;

int c, A[NN], B[NN];
void solve(){
    int n, m;
    cin >> n >> m;
    _for(i, 1, n) cin >> A[i];
    _for(i, 1, m) cin >> B[i];
    if(c <= 2){
        list<int> At;
        _for(i, 1, n) At.push_back(A[i]);
        function<int(int, string)> dfs = [&](int t, string ans){
            if(t == n - m){
                int i = 1;
                for(auto it = begin(At); it != end(At); ++i, ++it)
                    if(*it != B[i]) return 0;
                cout << "Yes\n";
                _for(i, 0, n - m - 1) cout << (ans[i] == 'l' ? 1 : 2) << " ";
                cout << "\n";
                return 1;
            }
            int d = 0;
            auto it = begin(At), nt = next(it);
            int a = *it, b = *nt;
            At.pop_front(), At.pop_front(), At.push_back(a ^ b), d = dfs(t + 1, ans + 'l');
            if(d) return 1;
            At.pop_back(), At.push_front(b), At.push_front(a);
            it = prev(end(At)), nt = prev(it);
            a = *it, b = *nt;
            At.push_front(a ^ b), At.pop_back(), At.pop_back(), d = dfs(t + 1, ans + 'r');
            At.pop_front(), At.push_back(b), At.push_back(a);
            return d;
        };
        if(!dfs(0, "")) cout << "No\n";
    }else if(c == 3){
        int res = 0;
        _for(i, 1, n) res ^= A[i];
        if(res == B[1]){
            cout << "Yes\n";
            _for(i, 1, n - 1) cout << 'l';
            cout << "\n";
        }else cout << "No\n";
    }/*else if(7 <= n && n <= 11){

    }*/else cout << "No\n";
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int T;
    cin >> c >> T;
    while(T--) solve();
    return 0;
}
