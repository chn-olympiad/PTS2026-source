#include<bits/stdc++.h>
//#define int long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
using namespace std;
const int N=200+10,KK=2000+10,inf=1e9;
bool MS;int id,used;
inline void Min(int&u,int v){v<u?u=v:u;}
int n,K;
char s[N];
namespace force
{
	char c[N];
	string ans[N];
	void check(int len)
	{
		
		//rep(i,1,len)cout<<c[i];cout<<'\n';}
		bool tag=0;
		int cnt=0;
		rep(l,1,len)
		{
			rep(r,l,len)
			{
				rep(i,l,min(r,n+l-1))
				{
					if(c[i]==s[i-l+1])
					{
						
					}
					else if(c[i]<s[i-l+1])
					{
						cnt++;
						goto end;
					}
					else
					{
						goto end;
					}
				}
				if(r-l+1<n)cnt++;
				else if(r-l+1==n)tag=1;
				end:;
			}
		}
		if(tag&&cnt==K&&!ans[len].size())
		{
			ans[len]="";
			rep(i,1,len)
			{
				ans[len]+=c[i];
			}
		}
	}
	void dfs(int deep)
	{
		if(deep-1>=n)
			check(deep-1);
		if(deep==16)
			return;
		c[deep]='0';
		dfs(deep+1);
		c[deep]='1';
		dfs(deep+1);
	}
	void getans()
	{
		rep(i,1,15)ans[i]="";
		dfs(1);
		rep(i,1,15)
		if(ans[i].size())
		{
			cout<<ans[i]<<'\n';
			return;
		}
		cout<<"Impossible\n";
	}
}
//namespace B
//{
//	int f[3010];
//	int val[N];
//	void getans()
//	{
//		rep(i,1,3000)
//		{
//			val[i]=val[i-1]+min(i,n-1);
//		}
//		bool tag=0;
//		while(les)
//		{
//			rep(i,1,3000)
//			{
//				if(val[i]>les)
//				{
//					les-=val[i];
//					break;
//				}
//			}
//			tag=1;
//		}
//	}
//}
//namespace A
//{
//	void getans()
//	{
//		
//	}
//}
void solve()
{
	cin>>n>>K;
	rep(i,1,n)
	{
		cin>>s[i];
	}
	if(id<=3)force::getans();
//	else if(id<=6)B::getans();
//	else if(id<=9)A::getans();
//	f[]
}
bool MT;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T=1;
	cin>>id>>T;
	while(T--)
		solve();
	cerr<<(&MS-&MT)/1048576.0<<"MB "<<clock()<<"ms\n";
	
}
/*
0 1
4 20
0011       



*/
