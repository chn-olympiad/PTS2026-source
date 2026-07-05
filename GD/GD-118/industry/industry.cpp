#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
#define lian(x,y) e[++em]=y,nx[em]=ls[x],ls[x]=em
using namespace std;
const int N=1e5+5,M=N*2,P=998244353;
int n,u,v,de[N],p,q,o1,o2,w;
int e[M],ls[N],nx[M],em;
int rk[N],c[N],a[N],m;
int z;
void calc_(int x,int y)
{
	if(x==y) {z+=(1<=w);return;}
	if(x==p) {z+=(2<=w);return;}
	if(y==p) {z+=(2<=w);return;}
	z+=(3<=w);
}
void calc(int x)
{
	if(o2==0) calc_(x,v);
	else
	{
		calc_(x,v);
		if(v==u) return;
		if(v!=p) calc_(x,p);
		if(u!=p) calc_(x,u);
	}
}
bool RK(int x,int y)
{
	int r1,r2;
	if(rk[x]<0) r1=rk[-rk[x]];
	else r1=rk[x];
	if(rk[y]<0) r2=rk[-rk[y]];
	else r2=rk[y];
	return r1<r2;
}
vector<int> d[N];
int cmp(int x,int y)
{
	if(rk[x]&&rk[y])
	{
		int r1,r2;
		if(rk[x]<0) r1=rk[-rk[x]];
		else r1=rk[x];
		if(rk[y]<0) r2=rk[-rk[y]];
		else r2=rk[y];
		if(r1<r2) return 1;
		if(r1>r2) return -1;
		return 0;
	}
	rep(i,0,(int)min(d[x].size(),d[y].size())-1)
	{
		int o=cmp(d[x][i],d[y][i]);
		if(o!=0) return o;
	}
	if(d[x].size()>d[y].size()) return 1;
	if(d[x].size()<d[y].size()) return -1;
	return 0;
}
void bld(int x,int fa)
{
	d[x].clear();
	for(int i=ls[x];i;i=nx[i]) if(fa!=e[i])
		bld(e[i],x),d[x].push_back(e[i]);
	sort(d[x].begin(),d[x].end(),RK);
	rep(i,1,m)
	{
		int o=cmp(x,a[i]);
		if(o==1)
		{
			per(j,i,m) rk[a[j]]=j+1,a[j+1]=a[j];
			a[i]=x,rk[x]=i,++m;
			return;
		}
		if(o==0) {rk[x]=-a[i];return;}
	}
	rk[x]=++m,a[m]=x;
}
int main()
{
	file("industry");
	int id;scanf("%d",&id);
	scanf("%d",&n);
	rep(i,1,n-1) scanf("%d%d",&u,&v),lian(u,v),lian(v,u),de[u]++,de[v]++;
	if(id==1)
	{
		rep(i,1,n) if(de[i]==n-1) p=i;
	}
	scanf("%d",&q);
	while(q--)
	{
		scanf("%d%d%d%d%d",&u,&v,&o1,&o2,&w),z=0;
		if(id==1)
		{
			if(o1==0) calc(u);
			else
			{
				calc(u);
				if(u!=v)
				{
					if(u!=p) calc(p);
					if(v!=p) calc(v);
				}
			}
			printf("%d\n",z);
			continue;
		}
		rep(i,1,n) rk[i]=0;
		m=0,bld(u,0);
		rep(i,1,n) if(rk[i]<0) rk[i]=rk[-rk[i]];
		rep(i,1,m) c[i]=0;
		rep(i,1,n) c[rk[i]]++;
		rep(i,1,m) c[i]+=c[i-1];
		printf("%d\n",(c[rk[v]-1]+1<=w));
	}
	return 0;
}