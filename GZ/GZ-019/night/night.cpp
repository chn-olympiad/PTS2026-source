//GZ-019 贵阳市第三实验中学 刘明远 
#include<bits/stdc++.h>
using namespace std;

int a[855],b[255],ans[255],n,m,tmp[255],f=0;

void dfs(int st,int l,int r,int nd)
{
	if(st==nd){
		int i=l;
		for(;i<=r;i++)
		{
			if(a[i]!=b[i-l+1])
				break;
		}
		if(i>r){
			for(i=1;i<=n-m;i++)
			{
				ans[i]=tmp[i];
			}
			f=1;
		}
		return ;
	}
	int l1=a[l],l2=a[l+1],r1=a[r],r2=a[r-1];
	a[r+1]=l1^l2;
	tmp[n-st+1]=1;
	dfs(st-1,l+2,r+1,nd);
	if(f) return;
	a[r+1]=0;
	a[l-1]=r1^r2;
	tmp[n-st+1]=2;
	dfs(st-1,l-1,r-2,nd);
	return ;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		f=0;
		scanf("%d%d",&n,&m);
		int sa=0,sb=0;
		for(int i=251;i<=n+250;i++){
			scanf("%d",&a[i]);
			sa^=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
			sb^=b[i];
		}
		if(sa!=sb){
			printf("No\n");
			continue;
		}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<n;i++)
			{
				printf("1 ");
			}
			printf("\n");
		}
		dfs(n,251,250+n,m);
		if(f)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
			{
				printf("%d ",ans[i]);
			}
			printf("\n");
		}
		else{
			printf("No\n");
		}
	}
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
