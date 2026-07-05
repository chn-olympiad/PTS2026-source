#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int N=300;
int n,m,s,l,a[2*N],b[N],head,tail,tp,ans[N];
bool flag=1;
inline int read()
{
	char x=getchar();
	int ans=0;
	while(x<'0'||x>'9')
		x=getchar();
	while(x>='0'&&x<='9')
	{
		ans=(ans<<1)+(ans<<3)+(x^48);
		x=getchar();
	}
	return ans;
}
bool judge()
{
	if(tail-head+1==m)
	{
		for(int i=1;i<=m;i++)
		{
//			cout<<a[i+head-1]<<" "<<b[i]<<endl;
			if(a[i+head-1]!=b[i])
				return false;
		}
		return true;
	}
	return false;
}
void dfs()
{
	if(flag)
		return ;
	if(judge())
	{
		puts("Yes");
		for(int i=1;i<=tp;i++)
			printf("%d ",ans[i]);
		puts("");
		flag=1;
		return ;
	}
	if(head==tail)
		return ;
	int x,y;
	tp++;
	
	x=a[head],y=a[head+1];
	head+=2;
	a[++tail]=x^y;
	ans[tp]=1;
	dfs();
	head-=2;
	a[head]=x,a[head+1]=y;
	tail--;
	
	x=a[tail],y=a[tail-1];
	tail-=2;
	a[--head]=x^y;
	ans[tp]=2;
	dfs();
	tail+=2;
	a[tail]=x,a[tail-1]=y;
	head++;
	tp--;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	freopen("qwq.out","w",stdout);
	int id=read();
	int T=read();
	for(;T;T--)
	{
		n=read(),m=read();
		head=N,tail=N-1;
		int suma=0,sumb=0;
		for(int i=1;i<=n;i++)
			suma^=(a[++tail]=read());
		for(int i=1;i<=m;i++)
			sumb^=(b[i]=read());
		if(suma!=sumb)
		{
			puts("No");
			continue;
		}
		if(id==1||id==2)
		{
			flag=0;
			dfs();
			if(!flag)
				puts("No");
		}
		else
		{
			puts("Yes");
			for(int i=1;i<n;i++)
				printf("1 ");
			puts("");
		}
	}
}
