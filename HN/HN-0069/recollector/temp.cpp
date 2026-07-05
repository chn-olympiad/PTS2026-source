#include<bits/stdc++.h>
using namespace std;

#define int long long

namespace pretharp {
    const int mod = 998244353;

    int qpow(int a, int k) {
        int res = 1;
        for(; k; k >>= 1, (a *= a) %= mod) {
            if(k & 1) { (res *= a) %= mod; }
        }
        return res;
    }
    int inv(int x) { return qpow(x, mod - 2); }

    void main() {
        for(int i = 1; i <= 1000; i ++) {
            for(int j = 1; j <= 1000; j ++) {
                if(i * inv(j) % mod == 549034400) { cout << i << " " << j << endl; }
            }
        }
    }
}

signed main() {
    freopen("temp.out", "w", stdout);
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