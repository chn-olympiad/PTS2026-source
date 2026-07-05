#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> vec,ans;
void foo(int l,int r) {
	for(int i = l; i <= r; i++) {
		ans[vec.back()] = i; vec.pop_back();
	}
}
int pp[100010],ss[100010];
inline int qry(int u,int v) {return min(pp[v],ss[u]);}
vector<int> perm(int n) {
	{
		pp[n-1] = n; int plc = 0;
		for(int i = n-2; i >= 0; i--) {
			pp[i] = query(0,i);
			if(!pp[i]) {plc = i+1; break;}
		} for(int i = plc-1; i >= 0; i--) pp[i] = 0;
		ss[0] = n;
		for(int i = 1; i <= plc; i++) ss[i] = query(i,n-1);
		for(int i = plc+1; i < n; i++) ss[i] = 0;
	}
	
	vec.clear(); ans = vector<int>(n);
	int x = qry(1,n-1);
	int l,c = !x; if(!x) l = 0;
	for(int i = 1; i < n; i++) {
		int cc = qry(0,i);
		if(!c) {if(!cc) continue; else l = i;}
		if(cc > c) {
			ans[i] = c; if(l) c = qry(l,i); else c = cc; foo(ans[i]+1,c-1);
			while(cc > c) {
				int tc = qry(--l,i);
				if(tc > c) {
					foo(c+1,tc-1); ans[l] = c;
				} else vec.push_back(l); c = tc;
			}
		} else vec.push_back(i);
	}
	return ans;
}
