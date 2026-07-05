#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
using namespace std;
const int N=500,K=250,M=0,P=998244353;
int n,m,a[N],b[N],c[N],s;
int fl;
void dg(int x,int y,int t)
{
	if(y-x+1==m)
	{
		rep(i,x,y) if(a[i]!=b[i-x+1]) return;
		printf("Yes\n");
		rep(i,1,n-m) printf("%d ",c[i]);
		printf("\n");
		fl=1;return;
	}
	int ax=a[x],ay=a[y];
	int ax_=a[x+1],ay_=a[y-1];
	a[y+1]=a[x]^a[x+1],c[t]=1,dg(x+2,y+1,t+1),a[y+1]=0,a[x]=ax,a[x+1]=ax_;
	if(fl) return;
	a[x-1]=a[y]^a[y-1],c[t]=2,dg(x-1,y-2,t+1),a[x-1]=0,a[y]=ay,a[y-1]=ay_;
}
int main()
{
	file("night");
	int id,T;scanf("%d%d",&id,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		rep(i,1,n) scanf("%d",&a[i+K]);
		rep(i,1,m) scanf("%d",&b[i]);
		if(m==1)
		{
			s=0;
			rep(i,1,n) s^=a[i+K];
			if(s==b[1])
			{
				printf("Yes\n");
				rep(i,1,n-m) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		if(id<=2)
		{
			fl=0,dg(1+K,n+K,1);
			if(fl==0) printf("No\n");
			continue;
		}
		printf("No\n");
	}
	return 0;
}