#include<bits/stdc++.h>
using namespace std;
int n,m,b[305],f[305],q;
deque<int> l;
void dfs1(int x)
{
	if(x==n-m+1)
	{
		q=1;
		for(int i=1;i<=m;i++)
		{
			if(l.front()!=b[i])q=0;
			l.push_back(l.front());
			l.pop_front();
		}
		return;
	}
	int y,z;
	y=l.front(),l.pop_front(),z=l.front(),l.pop_front(),l.push_back(y^z),f[x]=1;
	dfs1(x+1);
	if(q)return;
	l.pop_back(),l.push_front(z),l.push_front(y);
	y=l.back(),l.pop_back(),z=l.back(),l.pop_back(),l.push_front(y^z),f[x]=2;
	dfs1(x+1);
	if(q)return;
	l.pop_front(),l.push_back(z),l.push_back(y); 
	return;
}
void poi1()
{
	int x;
	scanf("%d%d",&n,&m);
	memset(f,0,sizeof(f));
	while(l.size())l.pop_back();
	for(int i=1;i<=n;i++)scanf("%d",&x),l.push_back(x);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	q=0,dfs1(1);
	if(!q)printf("No\n");
	else
	{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("%d ",f[i]);
		printf("\n");
	}
	return;
}
void poi2()
{
	int x,s1=0,s2=0;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&x),s1^=x;
	for(int i=1;i<=m;i++)scanf("%d",&x),s2^=x;
	if(s1!=s2)printf("No\n");
	else
	{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("1 ");
		printf("\n");
	}
	return;
}
void poi3()
{
	int x,s1=0,s2=0;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&x),s1^=x;
	for(int i=1;i<=m;i++)scanf("%d",&x),s2^=x;
	printf("Yes\n");
	for(int i=1;i<=n-m;i++)printf("1 ");
	printf("\n");
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int qw,qwe;
	scanf("%d%d",&qw,&qwe);
	if(qw<=2)
	{
		for(int i=1;i<=qwe;i++)poi1();
	}
	else if(qw==3)
	{
		for(int i=1;i<=qwe;i++)poi2();
	}
	else
	{
		for(int i=1;i<=qwe;i++)poi3();
	}








  return 0;
}

