#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

void init (int c, int t) {
    // freopen ("perm.in", "r", stdin);
    // freopen ("perm.out", "w", stdout);
    return; 
}

int Q (int l, int r) {
    // cout << l << ' ' << r << '\n';
    if (l <= r) return query (l, r);
    return -1;
}

vector < int > perm (int n) {
    vector < int > p (n);
    stack < int > st;
    
    int l = 0, r = n - 1, pos = -1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (Q (l, mid)) r = mid - 1, pos = mid;
        else l = mid + 1;   
    }

    p[pos] = 0;

    l = r = pos;

    int now = 1;

    // system ("pause");

    while (now < n) {
        // cout << "now " << now << ' ' << l << ' ' << r << '\n';

        int al = l, ar = r;

        while (al >= 0 || ar < n) {
            al --; if (al < 0) al ++; 
            ar ++; if (ar >= n) ar --;
            if (Q (al, ar) > now) break;
        }

        // system ("pause");

        // cerr << al << ' ' << ar << '\n';

        int L = Q (al, r), R = Q (l, ar);

        if (L > now) {
            for (int i = al + 1 ; i < l ; i ++) st.push (i);
        
            l = al; p[al] = now;
            
            for (int i = now + 1 ; i < L ; i ++) 
                p[st.top ()] = i, st.pop();

            now = L;
        }

        else {
            for (int i = r + 1 ; i < ar ; i ++) st.push (i);

            r = ar; p[ar] = now;

            for (int i = now + 1 ; i < R ; i ++)
                p[st.top ()] = i, st.pop ();

            now = R;
        }

        // system ("pause");
    }

    return p;
}
