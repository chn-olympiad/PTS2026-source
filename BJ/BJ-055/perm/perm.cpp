#include"perm.h"
#include<vector>
#include<queue>
#include<algorithm>

using namespace std;

typedef pair<int, int> pii;
#define fi first
#define se second

void init(int c, int t) {

}

vector<int> perm(int n) {
    vector<int> ar(n, 0), al(n, 0), a(n, 0), vis(n, 0);
    queue<int> q;
    vector<pii> g;
    int x = 0;
    ar[n - 1] = al[0] = n;
    for(int r = n - 2; r >= 0; r--) {
        ar[r] = query(0, r);
        if(ar[r] == 0) {
            x = r + 1;
            break;
        }
    }
    for(int l = 1; l <= x; l++) {
        al[l] = query(l, n - 1);
    }
    int l = x, r = x;
    for(int i = x; i < n - 1; i++) if(ar[i] < ar[i + 1]) a[i + 1] = ar[i], g.push_back(make_pair(a[i + 1], i + 1));
    for(int i = x; i > 0; i--) if(al[i] < al[i - 1]) a[i - 1] = al[i], g.push_back(make_pair(a[i - 1], i - 1));
    
    // cout << "x=" << x << endl;
    // for(int i = 0; i < n; i++) cout << al[i] << ' '; cout << '\n';
    // for(int i = 0; i < n; i++) cout << ar[i] << ' '; cout << '\n';
    // for(int i = 0; i < n; i++) cout << a[i] << ' '; cout << '\n';

    sort(g.begin(), g.end());
    int p = 0;
    for(pii y : g) vis[y.fi] = 1;
    g.push_back(make_pair(0x3f3f3f3f, 0));
    for(int i = 1; i < n; i++) {
        if(!vis[i]) {
            while(g[p].fi < i) {
                // cout << p << ' ' << g[p].fi << ' ' << g[p].se << endl;
                while(l > g[p].se) {
                    l--;
                    if(!a[l]) q.push(l);
                }
                while(r < g[p].se) {
                    r++;
                    if(!a[r]) q.push(r);
                }
                p++;
            }
            if(q.size()) a[q.front()] = i, q.pop();
            else {
                exit(0);
            }
        }
    }
    return a;
}