#include<bits/stdc++.h>
using namespace std;
const int N=250;
int n,m,c,t;
int a[N],b[N],f[N];
void solve1()
{
	if(n==m)
	{
		int chk=1;
		for(int i=1;i<=n;i++)
			chk&=a[i]==b[i];
		puts(chk?"Yes\n":"No\n");
		return ;
	}
	for(int i=1;i<=n-m;i++)
		f[i]=0;
	deque<int>q;
	for(int wow=1;wow<=(1<<n-m);wow++)
	{
		for(int i=1;i<=n;i++)
			q.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			int x,y;
			if(!f[i])
			{
				x=q.front(),q.pop_front();
				y=q.front(),q.pop_front();
				q.push_back(x^y);
			}
			else
			{
				x=q.back(),q.pop_back();
				y=q.back(),q.pop_back();
				q.push_front(x^y);
			}
		}
//		cout<<m<<' '<<q.size()<<endl;
		int chk=1;
		for(int i=1;i<=m;i++)
		{
			int k=q.front();
			q.pop_front();
			chk&=k==b[i];
		}
		while(!q.empty())q.pop_front();
		if(chk)
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				cout<<f[i]+1<<' ';
			cout<<endl;
			return ;
		}
		for(int i=1;i<=n-m;i++)
			if(f[i])f[i]=0;
			else
			{
				f[i]=1;
				break;
			}
	}
	puts("No");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		int s=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i],s^=a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(c<=2)
		{
			solve1();
			continue;
		}
		if(c==3)
		{
			if(s==b[1])
			{
				puts("Yes");
				for(int i=1;i<=n-m;i++)
					cout<<1<<' ';
				cout<<endl;
			}
			else puts("No");
			continue;
		}
	}
	return 0;
}

