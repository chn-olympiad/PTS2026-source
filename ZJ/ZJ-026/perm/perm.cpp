#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back

inline ll read(){ ll x; scanf("%lld",&x); return x; }

void init(int c, int t) {
	return;
}

vector<int> perm(int n) {
	vector<int>res(n,-1), pos(n,-1);
	vector<pair<int,int>>tmp;

	int lst=n,i;

	for(i=0;i<n;i++){
		if(i==n-1) break;
		int now=query(i+1,n-1);

		if(!now) break;
		if(now<lst) {
			res[i]=now;
			pos[now]=i;
			lst=now;
		}else tmp.pb(lst,i);
	}
	res[i]=0;
	pos[0]=i;

	lst=n;
	for(int j=n-1;j>i;j--){
		int now=query(0,j-1);
		if(now<lst){
			res[j]=now;
			pos[now]=j;
			lst=now;
		}else tmp.pb(lst,j);
	}

	sort(tmp.begin(), tmp.end());
	for(int j=n-1;j>=0;j--){
		if(!(~pos[j])){
			assert(tmp.back().fi < j);
			res[tmp.back().se]=j;
			tmp.pop_back();
		}
	}
	return res;
}
