#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
namespace luotianyi {
bitset<505> a[505],o;
bool f[505][505],d[505];
int sz(const vector<int>&t) { return t.size(); }
void revE(int u,int v) { a[u].flip(v),a[v].flip(u); }
void build(int n,int k) {
	memset(f,0,sizeof(f));
	int tot=0;
	for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(a[i][j]) tot^=1;
	if(tot) {
		o.reset(),f[n-1][n]^=1;
		for(int i=1;i<=k;++i) o[i]=1;
		for(int i=1;i<=k;++i) a[i]^=o,a[i][i]=0;
	}
	vector <int> h;
	memset(d,0,sizeof(d));
	for(int i=1;i<=n;++i) {
		for(int j=1;j<=n;++j) if(a[i][j]) d[i]^=1;
		if(d[i]) h.push_back(i);
	}
	for(int i=0;i<sz(h);i+=2) f[h[i]][h[i+1]]^=1,revE(h[i],h[i+1]);
	for(int x=1;x<=n;++x) if(d[x]) for(int y=1;y<=n;++y) if(!d[y]) revE(x,y);
	for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(a[i][j]) f[i][j]^=1;
	for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(f[i][j]) {
		vector <int> q;
		for(int x=1;x<=n;++x) if(x!=i&&x!=j) q.push_back(x);
		invert(q);
	}
}
void solve(int n,int k) {
	if(k==n-2) return build(n,k);
	vector <int> h;
	for(int i=1;i<n;++i) if(a[i][n]) h.push_back(i);
	if(sz(h)%2==1) {
		vector <int> q{n};
		while(sz(h)&&sz(q)<k) q.push_back(h.back()),h.pop_back();
		for(int i=1;i<n;++i) if(!a[i][n]&&sz(q)<k) {
			h.push_back(i),q.push_back(i);
		}
		invert(q),o.reset();
		for(int i=1;i<k;++i) o[q[i]]=1;
		for(int i=1;i<k;++i) a[q[i]]^=o,a[q[i]][q[i]]=0;
	}
	for(int i=0;i<sz(h);i+=2) {
		int x=h[i],y=h[i+1];
		vector <int> q{n,x};
		for(int t=1;t<n;++t) if(t!=x&&t!=y&&sz(q)<k) q.push_back(t);
		invert(q),q[1]=y,invert(q);
		for(int j=2;j<k;++j) revE(x,q[j]),revE(y,q[j]);
	}
	solve(n-1,k);
}
void starmap(int n,int m,int k,vector<int>u,vector<int>v) {
	for(int i=1;i<=n;++i) {
		a[i].reset();
		for(int j=1;j<=n;++j) if(i!=j) a[i][j]=1;
	}
	for(int i=0;i<m;++i) revE(u[i],v[i]);
	if(k%2==0) {
		int c=k*(k-1)/2,z=n*(n-1)/2;
		if(c%2==0&&z%2!=m%2) --z,revE(1,2);
		report(z);
	} else {
		memset(d,0,sizeof(d));
		for(int i=0;i<m;++i) d[u[i]]^=1,d[v[i]]^=1;
		vector <int> q;
		for(int i=1;i<=n;++i) if(d[i]!=(n-1)%2) q.push_back(i);
		int c=k*(k-1)/2,z=n*(n-1)/2-sz(q)/2;
		for(int i=0;i<sz(q);i+=2) revE(q[i],q[i+1]);
		if(c%2==0&&z%2!=m%2) {
			if(q.empty()) revE(1,2),revE(2,3),revE(1,3),z-=3;
			else {
				int x=q[0],y=q[1],t=(x>1?1:(y>2?2:3));
				revE(x,y),revE(x,t),revE(y,t),--z;
			}
		}
		report(z);
	}
	solve(n,k);
}
}
void init(int,int) { return ; }
void starmap(int n,int m,int k,int,vector<int>u,vector<int>v) {
	luotianyi::starmap(n,m,k,u,v);
}
