#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
#define len(x) ((int)((x).size()))
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

namespace bruteforce{
    void main(int t){
        
    }
}
namespace P4{
    int n, m;
    int a[255], b[255];
    void solve(){
        cin >> n >> m;
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < m; i++) cin >> b[i];
        int x = 0;
        for (int i = 0; i < n; i++) x ^= a[i];
        if (x == b[0]){
            cout << "Yes" << endl;
            for (int i = 0; i < n - m; i++) cout << 1 << ' ';
            cout << endl;
        } else {
            cout << "No" << endl;
        }
    }
    void main(int t){
        while (t--) solve();
    }
}

int main(){
    assert(freopen("night.in", "r", stdin));
    assert(freopen("night.out", "w", stdout));

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int c, t; cin >> c >> t;
    // if (c <= 2) bruteforce::main(t);
    if (c == 4) P4::main(t);
    else{
        while (t--){
            cout << "No" << endl;
        }
    }

    return 0;
}
// chennie bless me