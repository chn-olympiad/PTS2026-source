#include <bits/stdc++.h>
using namespace std;
const int MAXN=260;
int n,m;
int a[MAXN],b[MAXN];
int tmp[MAXN*3],ans[MAXN],fla;
void dfs(int id,int l,int r)
{
	if(fla) return;
	if(id==n-m+1)
	{
		bool o=0;
		for(int i=l;i<=r;i++)
			if(b[i-l+1]!=tmp[i])
				{ o=1; break;}
		if(!o)
		{
			fla=1; printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("%d ",ans[i]);
			printf("\n");
		}
		return;
	}
	int x=tmp[l],y=tmp[l+1],z=tmp[r+1];
	tmp[r+1]=(x^y); ans[id]=1; dfs(id+1,l+2,r+1);
	tmp[l]=x; tmp[l+1]=y; tmp[r+1]=z;
	x=tmp[r-1]; y=tmp[r]; z=tmp[l-1];
	tmp[l-1]=(x^y); ans[id]=2; dfs(id+1,l-1,r-2);
	tmp[r-1]=x; tmp[r]=y; tmp[l-1]=z;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,T; scanf("%d%d",&id,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		if(m==1)
		{
			for(int i=2;i<=n;i++) a[1]=(a[1]^a[i]);
			if(a[1]==b[1])
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		for(int i=n+1;i<=2*n;i++) tmp[i]=a[i-n];
		fla=0; dfs(1,n+1,2*n);
		if(!fla) printf("No\n");
	}
	return 0;
}
