#include<bits/stdc++.h>
#define push push_back
#define vi vector<int>

using namespace std;
const int maxn=1e5+10;

int read() {
	int x=0,f=1;
	char c=getchar();
	while(!isdigit(c)) {
		if(c=='-') f=-1;
		c=getchar();
	} while(isdigit(c)) {
		x=(x<<1)+(x<<3)+(c-'0');
		c=getchar();
	} return x*f;
}

int type,n,rt,q;
int s,t,ox,oy,r;
vi g[maxn],v1,v2;

bool chk(int x,int y,int r) {
	if(x==rt) {
		if(y==rt) return (1<=r);
		else return (2<=r);
	}
	else {
		if(y==rt) return (2<=r);
		if(x==y) return (1<=r);
		else return (3<=r);
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	type=read();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		g[u].push(v),g[v].push(u);
	} 
	for(int i=1;i<=n;i++) {
		if(g[i].size()>g[rt].size()) rt=i;
	}
	q=read();
	while(q--) {
		int ans=0;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		v1.clear(),v2.clear();
		if(ox==0) v1.push(s);
		else {
			if(s!=rt && t!=rt) v1.push(rt);
			v1.push(s),v1.push(t);
		}
		
		if(oy==0) v2.push(t);
		else {
			if(s!=rt && t!=rt) v2.push(rt);
			v2.push(s),v2.push(t);
		}
		for(int u:v1) {
			for(int v:v2) {
				ans+=chk(u,v,r);
			}
		} cout<<ans<<"\n";
	}
	return 0;
}