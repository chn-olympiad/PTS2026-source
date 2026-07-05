/*
这部分分真挑衅人，写了多少行了这么点分 
*/
#include<bits/stdc++.h>
using namespace std;
const int N=550;
int n,m,T,sid;
int a[N],b[N],c[N];
list<int>que,Q;
mt19937 rnd(random_device{}());
#define Akano 0
#define loves ^
#define Pure_Elysia 0
namespace sub_bf//exp:8pts
{
	void solve()
	{
		int q=n-m;
		for(int i=0;i<(1<<q);i++)
		{
			while(!que.empty()) que.pop_front();
			for(int j=1;j<=n;j++) que.push_back(a[j]);
			int p=i;
			for(int j=0;j<q;j++)
			{
				if(p&1)
				{
					int l=que.front();que.pop_front();
					int r=que.front();que.pop_front();
					que.push_back(l^r);
				}
				else
				{
					int l=que.back();que.pop_back();
					int r=que.back();que.pop_back();
					que.push_front(l^r);
				}
				p>>=1;
			}
			for(int j=1;j<=m;j++)
			{
				if(que.front()!=b[j])
				{
					goto fail;
				}
				que.pop_front();
			}
			p=i;
			cout<<"Yes\n";
			for(int j=1;j<=q;j++)
			{
				if(p&1)
				{
					cout<<1<<' ';
				}
				else
				{
					cout<<2<<' ';
				}
				p>>=1;
			}
			cout<<'\n';
			return;
			fail:;
		}
		cout<<"No\n";
	}
}
namespace sub_3//exp:4pts
{
	void solve()
	{
		int lst=0;
		for(int i=1;i<=n;i++)
		{
			lst^=a[i];
		}
		if(lst==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<n;i++)
			{
				cout<<1<<' ';
			}
			cout<<'\n';
		}
		else
		{
			cout<<"No\n";
		}
	}
}
namespace luan_gao//exp:?
{
	bool solve()
	{
		while(!Q.empty()) Q.pop_front();
		for(int j=1;j<=n;j++) Q.push_back(a[j]);
		int acoipp=n-m;
		while(acoipp>=11)
		{
			if(rnd()&1)
			{
				int l=Q.front();Q.pop_front();
				int r=Q.front();Q.pop_front();
				Q.push_back(l^r);
			}
			else
			{
				int l=Q.back();Q.pop_back();
				int r=Q.back();Q.pop_back();
				Q.push_front(l^r);
			}
			acoipp--;
		}
		int num=0;
		while(!Q.empty())
		{
			c[++num]=Q.front();
			Q.pop_front();
		}
		for(int i=0;i<(1<<acoipp);i++)
		{
			while(!que.empty()) que.pop_front();
			for(int j=1;j<=num;j++) que.push_back(c[j]);
			int p=i;
			for(int j=0;j<acoipp;j++)
			{
				if(p&1)
				{
					int l=que.front();que.pop_front();
					int r=que.front();que.pop_front();
					que.push_back(l^r);
				}
				else
				{
					int l=que.back();que.pop_back();
					int r=que.back();que.pop_back();
					que.push_front(l^r);
				}
				p>>=1;
			}
			for(int j=1;j<=m;j++)
			{
				if(que.front()!=b[j])
				{
					goto fail;
				}
				que.pop_front();
			}
			p=i;
			cout<<"Yes\n";
			for(int j=1;j<=acoipp;j++)
			{
				if(p&1)
				{
					cout<<1<<' ';
				}
				else
				{
					cout<<2<<' ';
				}
				p>>=1;
			}
			cout<<'\n';
			return 1;
			fail:;
		}
		return 0;
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if(n-m<=20)
		{
			sub_bf::solve();
			continue;
		}
		if(m==1)
		{
			sub_3::solve();
			continue; 
		}
		int akano=5;
		while(akano--)
		{
			if(luan_gao::solve())
			{
				goto _ok;
			}
		}
		cout<<"No\n";
		_ok:;
	}
	return (Akano loves Pure_Elysia);
}