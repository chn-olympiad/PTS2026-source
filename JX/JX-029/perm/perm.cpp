#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 30005;

int mn[N],ans[N];
set<int> S;

void init(int c,int t) {return;}

void insert(int p,int k) {
	S.erase(k);
	ans[p] = k;
}

std::vector<int> perm(int n) {
	S.clear();for(int i=1;i<=n;++i) S.insert(i);
	memset(mn,0,sizeof(mn));
	int k = query(1,n-1), tot = 2; mn[1] = -1; insert(1,k);

	int res;
	while(k!=0 && tot<n) {
		res = query(tot,n-1);
		if(res==k) mn[tot] = k+1;
		else mn[tot] = -1, k = res, insert(tot, res);
		++tot;
	}
	int lst = tot;
	k = query(0,n-2), tot = n-1, mn[n] = -1; insert(n,k);
	while(k!=0 && tot>=lst) {
		res = query(0,tot-2);
		if(res==k) mn[tot] = k+1;
		else mn[tot] = -1, k = res, insert(tot, res);
		--tot;
	}
	for(int i=1;i<=n;++i) {
		if(mn[i]>=0) insert(i,*(S.lower_bound(mn[i])));
	}
	vector<int> vec;
	for(int i=1;i<=n;++i) vec.push_back(ans[i]);
	return vec;
}