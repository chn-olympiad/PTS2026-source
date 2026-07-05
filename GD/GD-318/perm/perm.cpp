#include "perm.h"
#include <bits/stdc++.h> 
using namespace std;
const int N = 1e5 + 10;

vector<int> Ans;
int ans[N];
int n;
int pos0, nex;
int findl(int X, int ppp, int pos)
{
    int l = 0, r = ppp, p = -1;
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        int x = query(mid, pos);
        // cout << mid << " " << pos << " " << x << endl;
        if(x != X) l = mid + 1, p = mid, nex = x;
        else r = mid - 1;
    }
    return p;
}
int findr(int X, int ppp, int pos)
{
    int l = ppp, r = n - 1, p = -1;
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        int x = query(pos, mid);
        // cout << mid << " " << pos << " " << x << endl;
        if(x != X) r = mid - 1, p = mid, nex = x;
        else l = mid + 1;
    }
    return p;
}
int find0()
{
    int l = 0, r = n - 1, p = -1;
    // cout << l << " " << r << "DOJSIDJIDSJIJDISJIJDSIJDISD\n";
    while(l <= r)
    {
        int mid = (l + r) / 2;
        // cout << mid << " " << l << " " << r << endl;
        int x = query(0, mid);
        if(x) r = mid - 1, p = mid;
        else l = mid + 1;
    }
    return p;
}
int ex[N], C;
bool use[N], pt[N];
int getnnn[25] = {100, 10, 10, 10, 100, 100, 100, 100, 100, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000};
void init(int c, int t) {
    n = getnnn[c];
    C = c;
    return ;
}
std::vector<int> perm(int n) {
//	freopen("perm.in", "r", stdin);
//	freopen("perm.out", "w", stdout);
    if(C == 9 || C == 10)
    {
        for(int i = 0; i < n; i++) ex[i] = query(0, i);
        Ans.clear();
        int lst = 0, lsuse = 0;
        for(int i = 0; i < n; i++)
        {
            if(ex[i] == 1 && use[0] == 0)
            {
                use[0] = 1, pt[i] = 1, ans[i] = 0, lsuse = 0;
                continue;
            }
            if(i == 0) continue;
            if(ex[i] != ex[i - 1])
            {
                int co = ex[i - 1], now = ex[i] - 1;
                use[co] = 1, pt[i] = 1, ans[i] = co;
                // cout << i << " " << lst << " " << lsuse << endl;
                for(int j = lst; j < i; j++)
                {
                    if(!pt[j]) // j hasn't put number
                    {
                        while(use[lsuse] && lsuse != now) lsuse++; // find the unuse number
                        if(lsuse != now) use[lsuse] = 1, pt[j] = 1, ans[j] = lsuse;
                        else{ lst = j; break; }
                    }
                }
                lsuse = now;
            }
        }
        // cout << lst << endl;
        for(int j = lst; j < n; j++)
        {
            if(!pt[j]) // j hasn't put number
            {
                while(use[lsuse] && lsuse != n) lsuse++; // find the unuse number
                if(lsuse != n) use[lsuse] = 1, pt[j] = 1, ans[j] = lsuse;
                else break;
            }
        }
        for(int i = 0; i < n; i++) use[i] = 0, pt[i] = 0;
        for(int i = 0; i < n; i++) Ans.push_back(ans[i]);
        return Ans;
    }
    int P = find0();
    int L = P, R = P, lsuse = 0;
/*
0 1
6
4 2 3 5 0 1
*/
    // cout << L << " " << R << endl;
    for(int i = 0; i < n; i++) ans[i] = -1;
    use[0] = 1, ans[P] = 0;
    Ans.clear();
    for(int now = 1; now < n; now++)
    {
        if(use[now]) continue;
        int al = findl(now, L, R), ar = findr(now, R, L);
        // cout << now << " " << al << " " << ar << "   " << L << " " << R << endl;
        if(al != -1)
        {
            // cout << nex << endl;
            use[now] = 1, ans[al] = now;
            for(int j = al + 1; j < R; j++)
            {
                if(ans[j] != -1) continue;
                while(use[lsuse] && lsuse != nex) lsuse++; // find the unuse number
                if(lsuse != nex) use[lsuse] = 1, ans[j] = lsuse;
                else break;
            }
            L = al;
        }
        else
        {
            // cout << nex << endl;
            use[now] = 1, ans[ar] = now;
            for(int j = L + 1; j < ar; j++)
            {
                if(ans[j] != -1) continue;
                while(use[lsuse] && lsuse != nex) lsuse++; // find the unuse number
                if(lsuse != nex) use[lsuse] = 1, ans[j] = lsuse;
                else break;
            }
            R = ar;
        }
        lsuse = now;
        // for(int j = 0; j < n; j++) cout << ans[j] << " ";
        // puts("");
    }
    for(int j = 0; j < n; j++)
    {
        if(ans[j] == -1) // j hasn't put number
        {
            while(use[lsuse] && lsuse != n) lsuse++; // find the unuse number
            if(lsuse != n) use[lsuse] = 1, pt[j] = 1, ans[j] = lsuse;
            else break;
        }
    }
    // for(int i = 0; i < n; i++) cout << ans[i] << " ";
    // puts("");
    for(int i = 0; i < n; i++) Ans.push_back(ans[i]);
    for(int i = 0; i < n; i++) use[i] = 0, pt[i] = 0;
    return Ans;
}
/*
0 1
6
4 2 3 5 0 1

1 2 3 4 1 1


10 1
8
0 3 2 7 1 5 4 6
0 1 2 2 1 4 1 1
*/
