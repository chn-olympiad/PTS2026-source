#include "perm.h" 
#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)
bool MemoryST;

void init(int c, int t) {
	return ;
}

const int N = 3e4 + 10;

int p[N], vs[N];

vi perm(int n) {
	if(n==1) {
		return {0};
	} else if(n==2) {
		if(query(0,0)) return {0,1};
		return {1,0}; 
	}
	int l=1,r=n-2;
	p[l-1]=query(l,r+1);
	p[r+1]=query(l-1,r);
	int x=p[l-1], y=p[r+1], c=n-1;
	rep(i,0,n-1) vs[i]=0;
	vs[x]=vs[y]=1;
	while(l<=r) {
//		cout << l << " " << r << " " << x << " " << y << "\n";
		while(vs[c])c--;
		if(x<y) {
			--r;
			int z=query(l-1,r);
			if(y!=z) p[r+1]=y=z, vs[z]=1;
			else p[r+1]=c, vs[c]=1;
		} else {
			++l; 
			int z=query(l,r+1);
			if(x!=z) p[l-1]=x=z, vs[z]=1;
			else p[l-1]=c, vs[c]=1;
		}
	}
	vi P;
	rep(i,0,n-1) P.pb(p[i]); //cout << p[i] << " "; cout << "\n";
	return P; 
}
