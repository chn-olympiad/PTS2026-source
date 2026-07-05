# include "perm.h"
# include <bits/stdc++.h>
# define fr front
# define fir first
# define sec second
# define pb push_back
# define lb lower_bound
# define up upper_bound
# define all(x) x.begin(), x.end()
# define mem(a, b) memset(a, b, sizeof(a))

# define sqr(x) ((x) * (x))
# define geti(x, i) (((x) >> (i)) & 1)
# define set1(x, i) ((x) | (1 << (i)))
# define set0(x, i) ((x) & (~(1 << (i))))

# define lc t[p].l
# define rc t[p].r
# define ls(p) p << 1
# define rs(p) p << 1 | 1
# define lson ls(p), l, mid
# define rson rs(p), mid + 1, r

# define each1(x, a) for(auto x : a)
# define each2(x, a) for(auto &x : a)
# define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
# define pre(i, a, b) for(int i = (a); i >= (b); -- i) 
# define G(i, h, u, ne) for(int i = h[u]; i; i = ne[i]) 
using namespace std;

using DB = double;
using LL = long long;
using LDB = long double;
using PII = pair<int, int>;
using ULL = unsigned long long;

const int INF1 = 0x3f3f3f3f, INF2 = INT_MAX;
const LL INF3 = 1e18, INF4 = 0x3f3f3f3f3f3f3f3f, INF5 = LLONG_MAX;

int sub;

void init(int c, int t){
	sub = c;
    return;
}

namespace sub2{
	const int N = 3e4 + 10;
	
	int n, nl, nr;
	int a[N], pos[N];//a,位置上的数 pos,数的位置 
	map<int, int> mex[N];
	vector<int> ans;
	
	void solve(){
		rep(i, 1, n - 1){
//			cerr << i - 1 << " is find\n";
			
			if(~pos[i]){
				if(i == n - 1) return;
				
				nl = min(nl, pos[i]), nr = max(nr, pos[i]);
				if(!mex[nl].count(nr)) mex[nl][nr] = query(nl, nr);
				
				int j = i + 1, now = nl + 1;
				while(j <= mex[nl][nr] - 1){
					if(~pos[j]){
						j ++;
						continue;
					}
					
					while(~a[now]) now ++;
					a[now] = j;
					pos[j] = now;
					j ++;
				}
				
				continue;
			}
			
			if(!mex[0].count(nr)) mex[0][nr] = query(0, nr);
			
			if(mex[0][nr] > i){
				int l = 1, r = nl - 1;
				while(l < r){
					if(r == l + 1){
						mex[r][nr] = query(r, nr);
						if(mex[r][nr] > i) l = r;
						else r = l;
						break;
					}
					
					int mid = l + r >> 1;
//					cerr << l << " " << mid << " " << r << "\n";
					if(!mex[mid].count(nr)) mex[mid][nr] = query(mid, nr);
					if(mex[mid][nr] > i) l = mid;
					else r = mid - 1;
				}
				
				a[l] = i, pos[i] = l;
				nl = l;
				if(!mex[nl].count(nr)) mex[nl][nr] = query(nl, nr);
				int j = i + 1, now = nl + 1;
				while(j <= mex[nl][nr] - 1){
					while(~a[now]) now ++;
					a[now] = j;
					pos[j] = now;
					j ++;
				}
			}
			
			else{
				int l = nr + 1, r = n - 2;
				while(l < r){
//					if(r == l + 1){
//						mex[r][nr] = query(r, nr);
//						if(mex[r][nr] > i) l = r;
//						else r = l;
//						break;
//					}
					
					int mid = l + r >> 1;
					if(!mex[nl].count(mid)) mex[nl][mid] = query(nl, mid);
					if(mex[nl][mid] > i) r = mid;
					else l = mid + 1;
				}
				
				a[l] = i, pos[i] = l;
				nr = l;
				if(!mex[nl].count(nr)) mex[nl][nr] = query(nl, nr);
				int j = i + 1, now = nr - 1;
				while(j <= mex[nl][nr] - 1){
					while(~a[now]) now --;
					a[now] = j;
					pos[j] = now;
					j ++;
				}
			}
		}
	}
	
	std::vector<int> main(int nnn){
		n = nnn;
		nl = nr = -1;
		rep(i, 0, n - 1){
			a[i] = pos[i] = -1;
			mex[i].clear();
		}
		
		a[0] = mex[1][n - 1] = query(1, n - 1);
		a[n - 1] = mex[0][n - 2] = query(0, n - 2);
		pos[a[0]] = 0, pos[a[n - 1]] = n - 1;
		if(!a[0]) nl = nr = 0;
		if(!a[n - 1]) nl = nr = n - 1;
		if(nl == -1){
			int l = 0, r = n - 1;
			while(l < r){
				int mid = l + r >> 1;
				mex[l][mid] = query(l, mid);
				if(!mex[l][mid]) l = mid + 1;
				else r = mid;
			}
			
			nl = l, nr = l;
			a[l] = 0;
			pos[a[l]] = l;
		}
		
		solve();
		
		ans.clear();
		rep(i, 0, n - 1) ans.pb(a[i]);
		return ans;
	}
}

std::vector<int> perm(int n){
	return sub2::main(n);
}
/*
4 1
6
4 2 3 5 0 1
*/
/*
4 10
10
9 1 2 7 3 4 8 6 0 5 
10
3 8 9 6 5 1 2 0 7 4 
10
9 3 7 4 8 2 5 6 0 1 
10
2 8 1 6 5 7 3 0 9 4 
10
1 0 5 4 8 2 7 6 3 9 
10
8 4 6 9 2 3 1 7 0 5 
10
2 4 3 9 8 0 6 7 1 5 
10
4 7 5 2 1 0 6 9 3 8 
10
5 9 3 4 7 0 1 6 2 8 
10
4 0 3 8 2 5 1 7 6 9 
*/
/*
1 1
10
8 4 6 9 2 3 1 7 0 5
ans:
i: 1 8 4 6 7 2 3 1 9 0 5
i: 2 8 4 6 7 2 9 1 3 0 5
i: 3 8 4 6 9 2 3 1 7 0 5
i: 4 8 4 6 9 2 7 1 3 0 5
i: 5 8 4 7 6 2 3 1 9 0 5
i: 6 8 4 7 6 2 9 1 3 0 5
i: 7 8 4 7 9 2 3 1 6 0 5
i: 8 8 4 7 9 2 6 1 3 0 5
i: 9 8 4 9 6 2 3 1 7 0 5
i: 10 8 4 9 6 2 7 1 3 0 5
i: 11 8 4 9 7 2 3 1 6 0 5
i: 12 8 4 9 7 2 6 1 3 0 5
Correct.
55
*/
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/