#include<bits/stdc++.h>
using namespace std;
namespace sub1
{
	int n, k;
	string s;
	void solve()
	{
		cin>>n>>k;
		cin>>s;
		for(int l=n; l<=15; l++)
		{
			for(int t=0; t<1<<l; t++)
			{
				string now;
				for(int i=0; i<l; i++)
				{
					if(t>>i&1)now.push_back('1');
					else now.push_back('0');
				}
				int cnt=0, bj=0;
				for(int i=0; i<l; i++)
				{
					for(int j=i; j<l; j++)
					{
						if(now.substr(i, j-i+1)<s)cnt++;
						if(now.substr(i, j-i+1)==s)bj=1;
					}
				}
				if(cnt==k && bj)
				{
					cout<<now<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible"<<'\n';
	}
}
namespace sub2
{
	constexpr int N=2005;
	int n, k;
	string s;
	int from[N*2][N], f[N*2][N], sum[N];
	void solve()
	{
		memset(from, 0, sizeof from);
		memset(f, 0, sizeof f);
		cin>>n>>k>>s;
		if(n==1 || n*(n+1)/2-1>k)
		{
			cout<<"Impossible\n";
			return;
		}
		for(int i=1; i<n; i++)sum[i]=i*(i+1)/2;
		for(int i=n; ; i++)
		{
			sum[i]=n*(n-1)/2+(n-1)*(i-n+1);
			if(sum[i]>k)break;
		}
		f[0][0]=1;
		for(int i=0; ; i++)
		{
			if(f[i][k])
			{
				int now1=i, now2=k;
				string res;
				while(now1)
				{
					int x=from[now1][now2];
					now1-=x+1;
					now2-=sum[x];
					for(int i=1; i<=x; i++)res.push_back('0');
					if(now1)res.push_back('1');
				}
				cout<<res<<'\n';
				return;
			}
			for(int j=0; j<k; j++)
			{
				if(!f[i][j])continue;
				for(int l=1; j+sum[l]<=k; l++)
				{
					f[i+l+1][j+sum[l]]=1;
					from[i+l+1][j+sum[l]]=l;
				}
			}
		}
	}
}
namespace sub3
{
	int n, k;
	string s;
	void solve()
	{
		cin>>n>>k>>s;
		if(n*(n+1)/2-1>k)
		{
			cout<<"Impossible\n";
			return;
		}
		for(int i=n; ; i++)
		{
			if(i*(i+1)/2-1>=k)
			{
				int b=i*(i+1)/2-1-k, a=i-b-n;
				for(int j=1; j<=a; j++)cout<<'0';
				for(int j=1; j<=n; j++)cout<<'1';
				for(int j=1; j<=b; j++)cout<<'0';
				cout<<'\n';
				return;
			}
		}
	}
}
namespace sub4
{
	int n, k;
	string s;
	void solve()
	{
		cin>>n>>k;
		cin>>s;

	}
}
namespace sub5
{
	constexpr int N=2005;
	int n, k, to[N], cnt[N][2], e[N][2];
	string s;
	struct node
	{
		int i, j, k, s, bj;
		string res;
		node(){i=j=k=s=0;}
	};
	void solve()
	{
		cin>>n>>k>>s;
		queue<node> q;
		node be;
		q.push(be);
		for(int i=1; i<n; i++)
		{
			string now=s.substr(0, i);
			now+='0';
			for(int j=0; j<=i; j++)
			{
				if(now.substr(i-j, j)==s.substr(0, j))
				{
					if(s[j]>now[i])cnt[i][0]++;
				}
				else
				{
					if(now.substr(i-j+1, j)==s.substr(0, j))
					{
						e[i][0]++;
					}
				}
			}
			now.pop_back();
			now+='1';
			for(int j=0; j<=i; j++)
			{
				if(now.substr(i-j, j)==s.substr(0, j))
				{
					if(s[j]>now[i])cnt[i][1]++;
				}
				else
				{
					if(now.substr(i-j+1, j)==s.substr(0, j))
					{
						e[i][1]++;
					}
				}
			}
			now.pop_back();
			if(s[i]=='0')now+='1';
			else now+='0';
			to[i]=0;
			for(int j=i; j; j--)
			{
				if(now.substr(i-j+1, j)==s.substr(0, j))
				{
					to[i]=j;
					break;
				}
			}
		}
		for(int j=n-1; j; j--)
		{
			if(s.substr(n-j, j)==s.substr(0, j))
			{
				to[n]=j;
				break;
			}
		}
		set<array<int, 5>>st;
		while(q.size())
		{
			auto now=q.front();
			q.pop();
			if(st.count({now.i, now.j, now.k, now.s, now.bj}))continue;
			st.insert({now.i, now.j, now.k, now.s, now.bj});
			if(now.s==k && now.bj)
			{
				cout<<now.res<<'\n';
				return;
			}
			//0
			{
				int Newk, News, Newj;
				if(now.k==0)
				{
					if(s[0]=='0')Newk=1;
					else Newk=0;
				}
				else
				{
					if(s[now.k]=='0')
					{
						if(now.k==n-1)Newk=to[n];
						else Newk=now.k+1;
					}
					else
					{
						Newk=to[now.k];
					}	
				}
				Newj=now.j+cnt[now.k][0];
				News=now.s+Newj+e[now.k][0];
				string Newres=now.res+'0';
				node New;
				New.i=now.i+1;
				New.j=Newj;
				New.k=Newk;
				New.s=News;
				New.res=Newres;
				q.push(New);
			}
			{
				int Newk, News, Newj;
				if(now.k==0)
				{
					if(s[0]=='1')Newk=1;
					else Newk=0;
				}
				else
				{
					if(s[now.k]=='1')
					{
						if(now.k==n-1)Newk=to[n];
						else Newk=now.k+1;
					}
					else
					{
						Newk=to[now.k];
					}	
				}
				Newj=now.j+cnt[now.k][1];
				News=now.s+Newj+e[now.k][1];
				string Newres=now.res+'1';
				node New;
				New.i=now.i+1;
				New.j=Newj;
				New.k=Newk;
				New.s=News;
				New.res=Newres;
				q.push(New);
			}
		}
		cout<<"Impossible\n";
	}
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	cin>>c>>T;
	if(c<=3)
	{
		while(T--)sub1::solve();
		return 0;
	}
	if(c<=6)
	{
		while(T--)sub2::solve();
		return 0;
	}
	if(c<=9)
	{
		while(T--)sub3::solve();
		return 0;
	}
	if(c<=15)
	{
		while(T--)sub5::solve();
		cerr<<clock();
		return 0;
	}
}