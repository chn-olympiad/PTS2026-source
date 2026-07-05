#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
//#define int long long
#define gc() (p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
char ibuf[1<<20],*p1,*p2;
inline void read(int &x)
{
	int ch=gc();bool f=0;x=0;
	for(;!isdigit(ch);ch=gc())if(ch=='-')f=1;
	for(;isdigit(ch);ch=gc())x=x*10+ch-'0';
	if(f)x=-x;
} 
template<typename ...Args>
inline void read(int &x,Args&...args)
{
	read(x);read(args...);
}

//
const int N=200+12,mod=998244353;
int C,T,n,k,L=50,fl=0,mx=1e9,tg;
int a[N],b[N],ans[N],len;
bool chk(int l,int r)
{
	rep(i,1,n)
	{
		int j=l+i-1;
		if(j>r)return 1;
		else if(a[i]!=b[j])return b[j]<a[i];
	}
	return 0;
}
void solve()
{
	int fl1=0;
	if(len<n)return;
	rep(i,1,len-n+1)
	{
		int fl2=0;
		rep(j,1,n)
		if(a[j]!=b[i+j-1])
		{
			fl2=1;
			break;
		}
		if(!fl2)
		{
			fl1=1;
			break;
		}
	}
	if(!fl1)return;
	int tmp=0;
	rep(i,1,len)
	rep(j,i,len)
	tmp+=chk(i,j);
	if(tmp==k)
	{
		fl=1;
		if(len<mx)
		{
			mx=len;
			rep(i,1,len)ans[i]=b[i];
		}
	}
}
void dfs(int u)
{
	if(u>16)return;
	len=u-1;
	solve();
	b[u]=0;
	dfs(u+1);
	b[u]=1;
	dfs(u+1);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>C>>T;
	while(T--)
	{
		fl=0;mx=1e9;
		cin>>n>>k;
		rep(i,1,n)
		{
			char ch;
			cin>>ch;
			a[i]=ch=='1';
		}
		dfs(1);
		if(!fl)cout<<"Impossible\n";
		else
		{
			rep(i,1,mx)cout<<ans[i];
			cout<<'\n';
		}
	}
	return 0;
}