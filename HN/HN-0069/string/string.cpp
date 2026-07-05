#include<bits/stdc++.h>
using namespace std;

#define int long long

namespace pretharp {
    const int N = 20;
    int n, k, a[N];
    string s;

    int seq[N];
    bool suc;
    void dfs(int step, int tot) {
        if(step > tot) {
            int cnt = 0;
            for(int i = 1; i <= tot; i ++) {
                for(int j = i; j <= tot; j ++) {
                    bool same = 1;
                    for(int l = i; l <= j; l ++) {
                        if(seq[l] > a[l - i + 1]) { same = 0; break; }
                        if(seq[l] < a[l - i + 1]) { same = 0, cnt ++; break; }
                    }
                    if(same && j - i + 1 < n) { cnt ++; }
                    if(cnt > k) { break; }
                }
            }
            if(cnt == k) {
                for(int i = 1; i <= tot; i ++) { cout << seq[i]; }
                cout << endl, suc = 1;
            }
            return;
        }
        if(suc) { return; }
        seq[step] = 1, dfs(step + 1, tot);
        if(suc) { return; }
        seq[step] = 0, dfs(step + 1, tot);
    }

    void solve() {
        cin >> n >> k >> s;
        for(int i = 1; i <= n; i ++) { a[i] = s[i - 1] - '0'; }
        for(int i = n; i <= 15; i ++) {
            dfs(1, i);
            if(suc) { break; }
        }
        if(!suc) { cout << "Impossible" << endl; }
    }
    void init() {
        suc = 0;
    }

    void main() {
        int c = 0, t = 1;
        cin >> c >> t;
        for(; t --; ) { init(), solve(); }
    }
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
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