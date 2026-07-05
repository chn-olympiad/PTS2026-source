#include "perm.h"
#include <bits/stdc++.h>

#define ll long long 
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define D(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) ((int)x.size())
#define pii pair<int,int>
#define dout cerr
#define fi first
#define se second
using namespace std;

const int N = 3e4 + 5;
int ID;
bool vis[N];
int CNT;
void init(int c, int t) {
	ID = c;
    return;
}
std::vector<int> perm(int n) {
    vector<int> a(n);
    if (ID >= 9 && ID <= 10) {
        int l = 0, r = 1, tot = 1;
        int cur = 1;
        a[0] = 0;
        while (l < n) {
            r = l + 1;
            while (r < n) {
                int qwq = query(0, r);
                if (qwq != cur) {
                    D(j, r, l+1) a[j] = tot, ++tot;
                    cur = qwq;
                    l = r;
                    break;
                } 
                ++r;
            }
            if (r >= n) break;
        }
    } else if (ID >= 11 && ID <= 12) {
		F(i, 0, n) vis[i] = 0;
		int p = n;
		F(i, 1, n-1) {
			int cur = query(i, n-1);
			a[i-1] = cur, vis[cur] = 1;
			if (cur == 0) {
				p = i;
				break;
			}
		}
		F(i, 0, n-1) if (!vis[i]) {
			a[p++] = i;
		}
	} else {
		F(i, 0, n-1) a[i] = -1;
		
		int pl = n, pr = n, qwq = n;
		int cl = 0, cr = n-1;
		int mid = -1, cur = -1, ooo = 114514;
		while (cl < cr) {
			mid = (cl + cr) >> 1;
			cur = query(cl, mid);
			if (cur != 0) cr = mid;
			else cl = mid + 1;
		}
		pl = pr = cl, qwq = 1;
		a[pl] = 0;
		int tot = 1;
		while (qwq < n) {
			int lq = query(0, pr);
			if (lq > qwq) {
				int l = 0, r = pl - 1, res = 0;
				while (l <= r) {
					mid = (l + r) >> 1;
					cur = query(mid, pr);
					//~ ++CNT;
					if (cur > qwq) res = mid, ooo = cur, l = mid + 1;
					else r = mid - 1;
				} 
				F(j, res, pr) {
					//~ ++CNT;
					if (a[j] == -1) a[j] = tot++;
					if (tot >= ooo) break;
				}
				pl = res;
				qwq = ooo;
			} else {
				int l = pr + 1, r = n - 1, res = n - 1;
				while (l <= r) {
					mid = (l + r) >> 1;
					//~ ++CNT;
					cur = query(pl, mid);
					if (cur > qwq) res = mid, ooo = cur, r = mid - 1;
					else l = mid + 1;
				}
				D(j, res, pl) {
					//~ ++CNT;
					if (a[j] == -1) a[j] = tot++;
					if (tot >= ooo) break;
				}
				pr = res;
				qwq = ooo;
			}
		}
		
		//~ int pl = n, pr = n, qwq = n;
		//~ F(i, 0, n-1) {
			//~ int cur = query(i, i);
			//~ if (cur == 1) {
				//~ pr = pl = i, qwq = 1;
                //~ a[i] = 0;
				//~ break;
			//~ }
		//~ }
        //~ int tot = 1;
		//~ while (qwq < n) {
            //~ bool flag = 0;
			//~ D(i, pl-1, 0) {
				//~ int cur = query(i, pr);
                //~ if (cur > qwq) {
                    //~ F(j, i, pr) {
                        //~ if (a[j] == -1) a[j] = tot++;
                        //~ flag = 1;
                        //~ if (tot >= cur) break;
                    //~ }
                    //~ pl = i;
                    //~ qwq = cur;
                //~ }
			//~ }
            //~ if (flag) continue;
            //~ F(i, pr+1, n-1)  {
                //~ int cur = query(pl, i);
                //~ if (cur > qwq) {
                    //~ D(j, i, pl) {
                        //~ if (a[j] == -1) a[j] = tot++;
                        //~ if (tot >= cur) break;
                    //~ }
                    //~ pr = i;
                    //~ qwq = cur;
                //~ }
            //~ }
		//~ }
	}
    //~ cerr << CNT << '\n';
    //~ F(i, 0, n-1) dout << a[i] << ' '; dout << '\n';
    return a;
}

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
