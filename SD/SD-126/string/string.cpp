#include<bits/stdc++.h>
//#define int long long
#define ull unsigned long long
#define c(x) cerr<<#x<<" "<<x<<endl;
#define lowbit(x) (x&-x)
using namespace std;
const int N=20;
int c,t;
string s;

int ans[N];
bool flag=0;
int n,k;
void check(int len)
{
	string cnt="";
	for(int i=1;i<=len;i++)
	{
		if(ans[i]==0) cnt+='0';
		else cnt+='1';
	}
	int res=0;
	bool ok=0;
	for(int l=0;l<len;l++)
	{
		for(int r=l;r<len;r++)
		{
			string cur=cnt.substr(l,r-l+1);
			if(cur==s) ok=1;
			if(cur<s) res++;
		}
	}
	if(res==k&&ok)
	{
		flag=1;
		return ;
	}
	ok=0;
}
void dfs(int u,int len)
{
	if(u>len)
	{
		check(len);
		return ;
	}
	for(int i=0;i<=1;i++)
	{
		ans[u]=i;
		dfs(u+1,len);
		if(flag==1) return ; 
	}
}
void solve()
{
	cin>>n>>k;
	cin>>s;
	for(int len=n;len<=15;len++)
	{
		dfs(1,len);
		if(flag==1)
		{
			for(int i=1;i<=len;i++)
			{
				cout<<ans[i];
			}
			cout<<endl;
			flag=0;
			return ;
		} 
	}
	if(!flag)
	{
		cout<<"Impossible"<<endl;
	}
	flag=0;
	n=k=0;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		solve();
	}
	return 0;
}

