#include<bits/stdc++.h>

#include "perm.h"

#define int long long

const int N = 3e4 + 5;
int a[N], pos, buc[N];

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    pos = 0;
    for (int i = 0; i <= n + 2; i ++) {
        a[i] = -1, buc[i] = 0;
    }

    for (int l = 0, r = n - 1, mid; l <= r; ) {
        mid = (l + r) / 2;
        int req = query(l, mid);
        if (req > 0) {
            r = (pos = mid) - 1;
        } else {
            l = mid + 1;
        }
    }
    a[pos] = 0;
    int dir = (query(1, pos) == 1);
    
    int mx = 1;
    if (dir == 0) {
        for (int i = pos - 1; i >= 0; i --) {
            int req = query(i, pos);
            if (req > mx) {
                for(int j = i; j <= i + (req - mx) - 1; j ++) {
                    a[j] = mx + (j - i + 1) - 1;
                    buc[a[j]] = 1;
                }
                mx = req;
            }
        }
    } else {
        for (int i = pos + 1; i < n; i ++) {
            int req = query(pos, i);
            if (req > mx) {
                for (int j = i; j >= i - (req - mx) + 1; j --) {
                    a[j] = mx + (i - j + 1) - 1;
                    buc[a[j]] = 1;
                }
                mx = req;
            }
        }
    }
    
    if (dir == 0) {
        for (int i = pos, j = n - 1; i >= 0; i --, j --) {
            for(; j >= 0 && buc[j] == 1; j --);
            for(; i > 0 && a[i] != -1; i --);
            a[i] = j, buc[j] = 1;
        }
        for (int i = pos, j = 0; i < n; i ++, j ++) {
            for(; j <= n - 1 && buc[j] == 1; j ++);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
    } else {
        for (int i = pos, j = n - 1; i < n; i ++, j --) {
            for(; j >= 0 && buc[j] == 1; j --);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
        for (int i = 1, j = 0; i <= pos; i ++, j ++) {
            for(; j <= n - 1 && buc[j] == 1; j ++);
            for(; i < n && a[i] != -1; i ++);
            a[i] = j, buc[j] = 1;
        }
    }
    
    std::vector<int> ans;
    for (int i = 1; i <= n; i ++) {
        ans.push_back(a[i]);
    }
    std::cout << ans.size() << std::endl;
    return ans;
}

/*

Goodbye - The 1999

When the twilight fades away
The winds howl a wisful tune
Nothing gold can stay
We paint the sky with dust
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
"I an yours, you are mine"

Remember deeply
the first kiss
of out love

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
the say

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