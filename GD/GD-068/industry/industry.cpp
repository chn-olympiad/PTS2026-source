#include <iostream>
#include <cstdio>
using namespace std;
int c,n,m,k,d[100001];
int f(int x,int y) {
	if(x==k) return (y!=k)+1;
	if(x==y) return 1;
	return (y!=k)+2;
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;++i) {
		scanf("%d%d",&u,&v);
		++d[u];
		++d[v];
	}
	for(int i=1;i<=n;++i)
		if(d[i]==n-1) k=i;
	scanf("%d",&m);
	for(int i=1,s,t,ox,oy,r,u[4],v[4];i<=m;++i) {
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(s==t) {
			printf("%d\n",(f(s,s)<=r));
			continue;
		}
		if(ox) {
			u[0]=2;
			u[1]=s;
			u[2]=t;
			if(s!=k&&t!=k) u[u[0]=3]=k;
		}
		else u[u[0]=1]=s; 
		if(oy) {
			v[0]=2;
			v[1]=s;
			v[2]=t;
			if(s!=k&&t!=k) v[v[0]=3]=k;
		}
		else v[v[0]=1]=t;
		int ans=0;
		for(int x=1;x<=u[0];++x)
			for(int y=1;y<=v[0];++y) ans+=(f(u[x],v[y])<=r);
		printf("%d\n",ans); 
	}
	return 0;
}
