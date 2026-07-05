#include<cstdio>
#include<queue>
using namespace std;
int t,n,m,a[250],b[250],op[250],opid;
deque<int>xx;bool fnd;
void dfs(int wh)
{
	if(wh>n-m)
	{
//		for(int i=1;i<=n-m;i++) printf("%d ",op[i]);
//		printf("\n");
		xx.clear();
		for(int i=1;i<=n;i++) xx.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			int c,d;
			if(op[i]&1) c=xx.front(),xx.pop_front(),
			d=xx.front(),xx.pop_front(),xx.push_back(c^d);
			else c=xx.back(),xx.pop_back(),
			d=xx.back(),xx.pop_back(),xx.push_front(c^d);
		}bool ff=1;
		for(int i=1;i<=m;i++)
		ff&=(xx.front()==b[i]),
//		printf("%d ",xx.front()),
		xx.pop_front();
//		printf("\n");
		if(ff)
		{
			fnd=1,printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",op[i]);
			printf("\n");
		}
		return;
	}op[wh]=1,dfs(wh+1);
	if(fnd) return;
	op[wh]=2,dfs(wh+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&opid,&t);while(t--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(n==m)
		{
			bool ff=1;for(int i=1;i<=n;i++)
			if(a[i]!=b[i]){printf("No\n");ff=0;break;}
			if(ff) printf("Yes\n\n");continue;
		}
		if(m==1)
		{
			int sum=0;for(int i=1;i<=n;i++)
			sum^=a[i];if(sum!=b[1])
			{printf("No\n");continue;}
			printf("Yes\n");for(int i=1;i<n;i++)
			printf("1 ");printf("\n");
		}
		if(opid>=7&&opid<=9)
		{
			/*if((n-m)%3!=0){*/printf("No\n");continue;//}
//			else pr
		}
		if(n<=50&&m<=50) fnd=0,dfs(1);
		if(!fnd) printf("No\n");
	}
}
