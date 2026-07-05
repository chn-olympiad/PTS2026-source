#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int fa[30010];
void init(int c, int t){
	return;
}
int father(int p){
	return p == fa[p] ? p : fa[p] = father(fa[p]);
}
std::vector<int> perm(int n){
	vector<int> res(n);
	int x=n+1, y=0;
	for (int i=0; i<=n; i++)
		fa[i] = i;
	for (int i=0; i<n; i++){
		if (!i){
			int l=0, r=n-1;
			while (l < r){
				int mid=l+r>>1;
				if (query(0, mid))
					r = mid;
				else
					l = mid + 1;
			}
			res[l] = 0;
			fa[father(l)] = father(l+1);
			x = y = l;
		}
		else{
			if (query(x, y) > i){
				int pos=father(x);
				res[pos] = i;
				fa[father(pos)] = father(pos+1);
				continue;
			}
			int l=0, r=x-1, ans=-1;
			while (l <= r){
				int mid=l+r>>1;
				if (query(mid, y) > i){
					ans = mid;
					l = mid + 1;
				}
				else
					r = mid - 1;
			}
			if (ans != -1){
				res[ans] = i;
				fa[father(ans)] = father(ans+1);
				x = min(x, ans);
				y = max(y, ans);
				continue;
			}
			l = y + 1, r = n - 1;
			while (l < r){
				int mid=l+r>>1;
				if (query(x, mid) > i)
					r = mid;
				else
					l = mid + 1;
			}
			res[l] = i;
			fa[father(l)] = father(l+1);
			x = min(x, l);
			y = max(y, l);
		}
	}
	return res;
}