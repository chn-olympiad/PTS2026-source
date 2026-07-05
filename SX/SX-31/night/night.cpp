#include<bits/stdc++.h>
using namespace std;
int n,m;
short actio[500];
deque<int> a,b;
bool check()
{
	for(int i=0;i<m;i++)
	{
		int b_f=b[i],c_f=a[i];
		if(b_f!=c_f)
		return false;
	}
	return true;
}
bool dfs(int k)
{
	if(k==n-m+1)
	return check();

	for(int i=1;i<=2;i++)
	{
		actio[k]=i;
		int fir,sec;
		if(actio[k]==1)
		{
			fir=a.front();
			a.pop_front();
			sec=a.front();
			a.pop_front();
			a.push_back(fir^sec);
			if(dfs(k+1))return true;
			a.pop_back();
			a.push_front(sec);
			a.push_front(fir);
		}
		else
		{
			actio[k]=2;
			fir=a.back();
			a.pop_back();
			sec=a.back();
			a.pop_back();
			a.push_front(fir^sec);
			if(dfs(k+1))return true;
			a.pop_front();
			a.push_back(sec);
			a.push_back(fir);
		}
	}
	return false;
}
void answerto()
{
	printf("Yes\n");
	for(int i=1;i<=n-m;i++)
	{
		printf("%d ",actio[i]);
	}
	printf("\n");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	int d,t;
	scanf("%d%d",&d,&t);
	while(t--)
	{
		a.clear();
		b.clear();
		scanf("%d%d",&n,&m);
		int fir;
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&fir);
			a.push_back(fir);
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&fir);
			b.push_back(fir);
		}
		if(dfs(1))answerto();
		else printf("No\n");
	}
	return 0;
}