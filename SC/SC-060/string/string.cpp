/*
打部分分好麻烦啊 
还不知道能拿多少，期望 15+15+15=45
但看来时间问题比较大，并且 sub C 不知道怎么搞
只能 15+15+0=30 了 
*/
#include<bits/stdc++.h>
using namespace std;
const int N=250;
int a[N],b[N];
int n,k,sid,ret;
int T;
vector<char>ans;
namespace sub_A
{
	bool chk(int len)
	{
		for(int i=1;i<=len-n+1;i++)
		{
			for(int j=1;j<=n;j++)
			{
				if(b[j+i-1]!=a[j])
				{
					goto no;
				}
			}
			return 1;
			no:;
		}
		return 0;
	}
	int ty(int len)
	{
		int tot=0;
		int t;
		for(int i=1;i<=len;i++)
		{
			t=i;
			for(int j=1;j<=n;j++)
			{
				if(t>len) break;
				if(b[t]<a[j])
				{
					tot+=(len-t+1);
					break;
				}
				if(b[t]==a[j])
				{
					tot+=(j!=n);
					t++;
					continue;
				}
				if(b[t]>a[j])
				{
					break;
				}
			}
		}
		return tot;
	}
	void solve()
	{
		for(int i=n;i<=15;i++)
		{
			for(int j=0;j<(1<<i);j++)
			{
				int t=j;
				for(int k=1;k<=i;k++)
				{
					b[k]=(t&1);
					t>>=1;
				}
				if(!chk(i))
				{
					continue;
				}
				if(ty(i)==k)
				{
					for(int k=1;k<=i;k++)
					{
						cout<<b[k];
					}
					cout<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
		return;
	}
}
namespace sub_B//exp:15pts 
{
	int checker(int x)
	{
		int sum=0;
		int p=0;
		k=ret;
		k+=x*(n-1);
		int add=0;
		while(k)
		{
			p++;
			if(p<=n-1)
				sum=(p*(p+1))/2;
			else
				sum=(n*(n-1))+(n-1)*(p-n-1);
			if(sum>k)
			{
				p--;
				if(!p)
					return -1;
				if(p<=n-1)
					sum=(p*(p+1))/2;
				else
					sum=(n*(n-1))+(n-1)*(p-n-1);
				k-=sum;
				add++;
				for(int i=1;i<=p;i++)
				{
					add++;
				}
				p=sum=0;
			}
		}
		return add;
	}
	void gt(int x)
	{
		int sum=0;
		int p=0;
		k=ret;
		k+=x*(n-1);
		while(k)
		{
			p++;
			if(p<=n-1)
				sum=(p*(p+1))/2;
			else
				sum=(n*(n-1))+(n-1)*(p-n-1);
			if(sum>k)
			{
				p--;
				if(p<=n-1)
					sum=(p*(p+1))/2;
				else
					sum=(n*(n-1))+(n-1)*(p-n-1);
				k-=sum;
				ans.push_back('1');
				for(int i=1;i<=p;i++)
				{
					ans.push_back('0');
				}
				p=sum=0;
			}
		}
		return;
	}
	void solve()
	{
		ans.clear();
		k-=(n*(n-1))/2;
		k-=n-1;
		if(k<0||n==1)
		{
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<=n;i++)
		{
			ans.push_back('0');
		}
		int tui=0;
		while(k>=n-1)
		{
			ans.push_back('0');
			k-=n-1;
			tui++;
		}
		ret=k;
		int minn=1e9;
		int mini=0;
		for(int i=tui;i>=0;i--)
		{
			int qwq=checker(i);
			if(qwq!=-1)
			{
				if(qwq<minn)
				{
					minn=qwq;
					mini=i;
				}
			}
		}
		if(minn==1e9)
		{
			cout<<"Impossible\n";
			return;
		}
		gt(mini);
		for(auto q:ans)
		{
			if(mini)
			{
				mini--;
				continue;
			}
			cout<<q;
		}
		cout<<'\n';
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>T;
	while(T--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			char c;
			cin>>c;
			a[i]=c-48;
		}
		if(n<=15)
		{
			sub_A::solve();
			continue;
		}
		if(sid>=4&&sid<=6)
		{
			sub_B::solve();
			continue;
		}
		cout<<"Impossible\n";
	}
	return 0;
}