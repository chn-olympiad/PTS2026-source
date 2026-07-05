#include<bits/stdc++.h>
using namespace std;
int a,b,c,id0,id1,as[2001],dp[2001],pre[2001];
string d,out,e,f;

void print0(int p)
{
	if(!p)return;
	print0(p-as[pre[p]]);
	if(p-as[pre[p]])cout<<1;
	for(int i=1;i<=pre[p];i++)
	{
		cout<<0;
	}
}

void solve0()
{
	if(b==1||b*(b-1)/2>=c)
	{
		cout<<"Impossible\n";
		return;
	}
	for(int i=1;i<=c;i++)
	{
		as[i]=as[i-1]+min(i,b-1);
	}
	for(int i=1;i<=c;i++)
	{
		dp[i]=1e9;
		for(int j=1;j<=c;j++)
		{
			if(i<as[j])break;
			if(dp[i-as[j]]+j+1<dp[i])
			{
				dp[i]=dp[i-as[j]]+j+1;
				pre[i]=j;
			}
		}
	}
	print0(c);
	cout<<'\n';
	return;
}

void solve1()
{
	if(b*(b-1)/2>=c)
	{
		cout<<"Impossible\n";
		return;
	}
	return;
}

void solve()
{
	for(int i=1;i<=15;i++)
	{
		for(int j=0;j<1<<i;j++)
		{
			e="";
			for(int k=0;k<i;k++)
			{
				if((1<<k)&j)e+='1';
				else e+='0';
			}
			int chk0=0,chk1=0;
			for(int x=0;x<i;x++)
			{
				f="";
				for(int y=x;y<i;y++)
				{
					f+=e[y];
					if(f<d)chk0++;
					else if(f==d)chk1=1;
				}
			}
			if(chk0==c&&chk1)
			{
				cout<<e<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>a>>a;
	for(int i=1;i<=a;i++)
	{
		cin>>b>>c>>d;id0=id1=1;
		for(int j=0;j<b;j++)
		{
			if(d[j]!='0')id0=0;
			if(d[j]!='1')id1=0;
		}
		if(id0)solve0();
		else if(0)solve1();
		else solve();
	}
	return 0;
}
