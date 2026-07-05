#include<bits/stdc++.h>
using namespace std;

#define int long long

namespace pretharp {
    const int N = 5e3 + 5, mod = 998244353;
    int n, siz[N], ans;
    vector<int> v[N];

    int qpow(int a, int k) {
        int res = 1;
        for(; k; k >>= 1, (a *= a) %= mod) {
            if(k & 1) { (res *= a) %= mod; }
        }
        return res;
    }
    int inv(int x) { return qpow(x, mod - 2); }

    void dfs1(int x, int fa) {
        siz[x] = 1;
        for(int i : v[x]) {
            if(i == fa) { continue; }
            dfs1(i, x), siz[x] += siz[i];
        }
    }

    int dfs3(int x, int fa) {
        int res = 0, mx = 0, id = 0;
        for(int i : v[x]) {
            if(i == fa) { continue; }
            if(siz[i] > mx) { mx = siz[i], id = i; }
        }
        if(id) { return dfs3(id, x) + 1; }
        return 1;
    }

    void dfs2(int x, int fa) {
        int tot = 0;
        for(int i : v[x]) {
            if(i == fa) { continue; }
            dfs2(i, x);
        }
        for(int i : v[x]) {
            if(i == fa) { continue; }
            tot += dfs3(i, x);
        }
        // cout << "- " << x << " " << tot << endl;
        int itot = inv(tot);
        for(int i : v[x]) {
            if(i == fa) { continue; }
            // cout << "+ " << x << " " << i << " " << dfs3(i, x) << endl;
            (ans += (tot - dfs3(i, x) + mod) % mod * itot % mod * siz[i] % mod) %= mod;
        }
    }

    void solve() {
        cin >> n;
        for(int i = 1, x, y; i < n; i ++) {
            cin >> x >> y;
            v[x].push_back(y), v[y].push_back(x);
        }
        dfs1(1, 0);
        dfs2(1, 0);
        cout << ans << endl;
    }
    void init() {
        ans = 0;
        for(int i = 1; i <= n; i ++) { v[i].clear(); }
    }

    void main() {
        int c = 0, t = 1;
        cin >> c >> t;
        for(; t --; ) { init(), solve(); }
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    return pretharp::main(), 0;
}

/*

Goodbye - The 1999

When the twilight fades away
The winds howl a wisful tune
Nothing gold can stay
We paint the sky with the dust
In the silence of dark
You are my star

At the same crossroad
When the warm days grow cold
Leaves are falling down
to the ground
Fire can't burn down
my past into ashed
by now

As we weave
memories of time
Stitching,
"I am yours, you are mine"

Remember deeply
the first kiss
of our love

In the melancholy tropic we say goodbye
I see whispers in your eyes
In the melancholy tropic we kiss goodbye
You will find someone in your life

Years were flying by
We can't go back in time
You were my hometown
in my mind
Doves fly away
Only the good die young,
they say

As we weave
memories of time
Stitching,
"you and I'll be alright"

Remember deeply
the last kiss
of our love

In the melancholy tropic we say goodbye
I see whispers in your eyes
In the melancholy tropic we kiss goodbye
You will find someone in your life

You will find someone in your life

*/