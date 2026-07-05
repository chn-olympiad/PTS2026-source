#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e3;

int c,T;

int n,m;
int a[N], b[N];

int op[N];

bool check() {
    deque<int> dq;

    for(int i=1;i<=n;i++) {
        dq.push_back(a[i]);
    }

    for(int i=1;i<=n-m;i++) {
        if(op[i] == 1) {
            int val1 = dq.front();
            dq.pop_front();
            int val2 = dq.front();
            dq.pop_front();

            dq.push_back(val1 ^ val2);
        } else if(op[i] == 2) {
            int val1 = dq.back();
            dq.pop_back();
            int val2 = dq.back();
            dq.pop_back();

            dq.push_front(val1 ^ val2);
        }
    }

    if(dq.size() != m)
        return false;

    for(int i=1;i<=m;i++) {
        if(dq[i-1] != b[i])
            return false;
    }

    return true;
}

bool found = false;
int ans[N];

void dfs(int p) {
    if(found)
        return;

    if(p == n - m + 1) {
        if(check()) {
            found = true;
            // cerr<<"found: ";
            for(int i=1;i<=n-m;i++) {
                // cerr<<op[i]<<" ";
                ans[i] = op[i];
            }
        }

        return;
    }

    op[p] = 1;
    dfs(p+1);
    op[p] = 2;
    dfs(p+1);
}

void solve() {
    memset(a, 0, sizeof a);
    memset(b, 0, sizeof b);
    memset(op, 0, sizeof op);
    memset(ans, 0, sizeof ans);
    found = false;

    cin>>n>>m;
    for(int i=1;i<=n;i++) {
        cin>>a[i];
    }

    for(int i=1;i<=m;i++) {
        cin>>b[i];
    }
    
    if(c == 1 || c==2) {
        dfs(1);

        if(found) {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) {
                cout<<ans[i]<<" ";
            }
            cout<<"\n";
        } else {
            cout<<"No\n";
        }
    } else if(c == 3) {
        int val = 0;
        for(int i=1;i<=n;i++) {
            val ^= a[i];
        }

        if(val == b[1]) {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) {
                cout<<"1 ";
            }
            cout<<"\n";
        } else {
            cout<<"No\n";
        }
    } else {
        bool flag = false;

        for(int p=1;p<=n-1;p++) {
            int val1 = 0, val2= 0;

            for(int i=1;i<=p;i++) {
                val1 ^= a[i];
            }

            for(int i=p+1;i<=n;i++) {
                val2 ^= a[i];
            }

            if((val1 == b[1] && val2 == b[2]) || (val1 == b[2] && val2 == b[1])) {
                cout << "Yes\n";
                for(int i=1;i<=n-m;i++) {
                    cout <<"1 ";
                }
                cout<<"\n";
                flag = true;
                break;
            }
        }

        if(!flag)
            cout<<"No\n";
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    cin>>c>>T;

    while(T--)
        solve();
    
    return 0;
}