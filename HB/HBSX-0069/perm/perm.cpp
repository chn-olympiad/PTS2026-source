#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 10;
int c, p[N];

void init(int C, int T)
{
    c = C;
}

int find(int x)
{
    if (p[x] != x) p[x] = find(p[x]);
    return p[x];
}

void merge(int x, int y)
{
    int px = find(x), py = find(y);
    if (px != py) p[px] = py;
}

vector<int> perm(int n)
{   
    int ct = 0;
    vector<int> a(n, -1);
    for (int i = 0; i <= n; i ++ ) p[i] = i;
    if (c >= 9 && c <= 10)
    {
        a[0] = 0;
        int p = 1;
        int now = 1;
        for (int i = 1; i <= n - 1; i ++ )
        {
            int v = query(0, i);    
            if (v >= now + 1)
            {
                a[i] = now;
                // cerr << i << ' ' << now << ' ' << p << ' ' << v << endl;
                now = v;
                
                int tmp = v - 1;
                for (int j = p; j <= i - 1 && tmp > a[i]; j ++ ) 
                {
                    ct ++ ;
                    p = j + 1;
                    if (a[j] != -1) continue;
                    if (tmp == a[i]) tmp -- ;
                    a[j] = tmp -- ;
                } 
                
            }
        }
    }
    else if (c >= 11 && c <= 12)
    {
        int L = 0, R = n - 1;
        while (L < R)
        {
            int mid = (L + R + 1) >> 1;
            int v = query(mid, n - 1);
            if (v > 0) L = mid;
            else R = mid - 1;
        }        
        a[L] = 0;
        int l = L, r = L, cnt = 1;
        for (int i = 1; i < n; i ++ )
        {
            if (r < n - 1 && query(l, r + 1) == cnt + 1) a[ ++ r] = cnt ++ ;
            else a[ -- l] = cnt ++ ;
        }
       // cerr <<l << ' ' << r << endl;  
    }
    else 
    {
        int L = 0, R = n - 1;
        while (L < R)
        {
            int mid = (L + R + 1) >> 1;
            int v = query(mid, n - 1);
            if (v > 0) L = mid;
            else R = mid - 1;
           // cerr << L << ' ' << R << ' ' << endl;
        }       
        a[L] = 0, p[L] = L + 1;

        int now = 1, l = L, r = L;
        while (now < n)
        {
            int op = query(l, n - 1), ok = op > now;
            if (op > now) L = r + 1, R = n - 1;
            else L = 0, R = l - 1; 
         //   cerr << now << ' ' <<L << ' ' << R << endl;
            if (!ok)
            {
                while (L < R)
                {
                    int mid = (L + R + 1) >> 1;
                    int v = query(mid, r);
                    if (v > now) L = mid;
                    else R = mid - 1;
                // ct ++ ;
                // cerr << ct << endl;
                }                
            } 
            else 
            {
                while (L < R)
                {
                    int mid = (L + R) >> 1;
                    int v = query(l, mid);
                    if (v > now) R = mid;
                    else L = mid + 1;
                // ct ++ ;
                // cerr << ct << endl;
                }                     
            }

            int v = (ok ? query(l, L) : query(L, r));
            a[L] = now ++ ;
            l = min(l, L), r = max(r, L);
            merge(L, L + 1);
           // cerr << L << ' ' << now - 1 << endl;
           // cerr << now - 1 << ' ' << L << ' ' << l << ' ' << r << endl;
            
            if (v > now) 
            {
                for (int i = now; i <= v - 1; i ++ ) 
                {
                    int px = find(l);
                    a[px] = i, merge(px, px + 1);
                }
                now = v;
            }
          //  cerr << now << endl;
        }
    }

    //freopen("1.out", "w", stdout);
    // for (int i = 0; i < n; i ++ ) cerr << a[i] << ' ';
    // cerr << endl;
    return a;
}
