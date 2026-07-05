//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,k;
string s;
string t;
bool ending=false;
int fail[5010];

int getnxt(int x,char c)
{
	if(s[x+1]==c)
	{
		return x+1;
	}
	if(!x)
	{
		return 0;
	}
	return getnxt(fail[x],c);
}
bool KMP(string st)//s in st
{
	int lent=st.size();
	st=" "+st;
	for(int i=1,x=0;i<=lent;++i)
	{
		x=getnxt(x,st[i]);
		if(x==s.size()-1)
		{
			return true;
		}
	}
	return false;
}
void dfs(int len,int x)
{
//	cout<<t<<endl;
	if(ending)
	{
		return;
	}
	if(x==len+1)
	{
		int cnt=0;
		if(!KMP(t.substr(1,len)))
		{
			return;
		}
		for(int i=1;i<=len;++i)
		{
			for(int j=1;j<=len-i+1;++j)
			{
			
				string temp=t.substr(i,j);
				temp=" "+temp;
//				cout<<(temp)<<endl;
				cnt+=(temp<s);
			}
		}
//		cout<<cnt<<endl;
		if(cnt==k)
		{
			ending=true;
			for(int i=1;i<=len;++i)
			{
				cout<<t[i];
			}
			cout<<"\n";
			return;
		}
	}
	else
	{
		dfs(len,x+1);
		t[x]='1';
		dfs(len,x+1);
		t[x]='0';
	}
}
int dp[60][2010];//前i类物品恰好为j对 最短长度 
struct wupin
{
	int w;//增加的长度
	int v;//带来的对数 
}a[60];
int cnt[60];//每类物品用了几次 
void dfs2(int i,int j)//还原方案 
{
	if(i==0||j==0)
	{
		return;
	}
	
	if(dp[i-1][j]>=dp[i][j-a[i].v]+a[i].w)
	{
		cnt[i]++;
		dfs2(i,j-a[i].v);
	}
	else
	{
		dfs2(i-1,j);
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		memset(dp,0x3f,sizeof(dp));
		ending=false;
		cin>>n>>k;
		cin>>s;
		s=" "+s;
		for(int i=2,x=0;i<=n;++i)
		{
			x=getnxt(x,s[i]);
			fail[i]=x;
		}
		if(C<=3&&C>=1)
		{
			for(int i=1;i<=20;++i)
			{
				t.push_back('0');
			}
			for(int i=1;i<=15;++i)
			{
				dfs(i,1);
			}
			if(!ending)
			{
				cout<<"Impossible\n";
			}
		}
		else if(C<=6&&C>=4)
		{
			int ccccc=n*(n+1)/2-1;
			if(k<ccccc)
			{
				cout<<"Impossible\n";
				continue;
			}
			k-=ccccc;
			if(k==0)
			{
				for(int i=1;i<=n;++i)
				{
					cout<<s[i]<<"\n";
				}
				continue;
			}
			a[1].w=1;
			a[1].v=n-1;
			for(int i=2;i<n;++i)
			{
				a[i].v=i*(i-1)/2;
				a[i].w=i;	
			} 
			for(int i=1;i<=n-1;++i)
			{
				dp[i][0]=0;
			}
			for(int i=1;i<=n-1;++i)
			{
				for(int j=a[i].v;j<=k;++j)
				{
					dp[i][j]=min(dp[i-1][j],dp[i][j-a[i].v]+a[i].w);
				}
			}
			dfs2(n-1,k);
			for(int i=1;i<=n;++i)
			{
				cout<<s[i];
			}
			for(int i=1;i<=n-1;++i)
			{
				while(cnt[i])
				{
					if(i==1)
					{
						cout<<0;
					}
					else
					{
						cout<<1;
						for(int j=1;j<i;++j)
						{
							cout<<0;
						}
					}
					cnt[i]--;
				}
			}
			cout<<"\n";
		} 
	}
	return 0;
} 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 5
1 1
0
1 1
0
1 1
0
1 1
0
1 1
0

*/
