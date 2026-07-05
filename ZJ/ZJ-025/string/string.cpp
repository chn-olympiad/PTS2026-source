#include<iostream>
using namespace std;
namespace sub1
{
const int N=205;
char s[N],t[N];
int n,k;
int chk(int len,int sta)
{
	for(int i=1;i<=len;++i)t[i]='0'+(sta>>i-1&1);
	t[len+1]=0;
	int flg=0;
	for(int i=1;i+n-1<=len;++i)
	{
		int fl=1;
		for(int j=1;j<=n;++j)fl&=s[j]==t[i+j-1];
		if(fl){flg=1;break;}
	}
	if(!flg)return 0;
	int r=0;
	for(int i=1;i<=len;++i)
	{
		int p=0;
		while(t[i+p]==s[1+p])++p;
		if(p==n)r+=n-1;
		else if(t[i+p]<s[1+p])r+=len-i+1;
		else r+=p;
	}
	return r==k;
}
void ATRI()
{
	cin>>n>>k>>s+1;s[n+1]='!';
	for(int i=n;i<=15;++i)for(int sta=0;sta<1<<i;++sta)if(chk(i,sta))
		{for(int j=0;j<i;++j)cout<<(sta>>j&1);cout<<"\n";return;}
	cout<<"Impossible\n";
	
}
}
namespace sub2
{
const int N=55,M=2e3+5,T=505;
char s[N],ans[T];
struct dat{int j,k;bool o,c;}g[T][N][M][2];
int f[T][N][M][2];
void ATRI()
{
	int n,m;cin>>n>>m>>s+1;
	for(int i=0;i<T;++i)for(int j=0;j<=n;++j)for(int k=0;k<=m;++k)
		f[i][j][k][0]=f[i][j][k][1]=0;
	f[0][0][0][0]=1;
	int pi=-1,pj=-1,pk=-1,po=-1;
	for(int i=0;!~pi&&i+1<T;++i)for(int j=0;j<=n;++j)
	{
		if(f[i][j][m][1]){pi=i,pj=j,pk=m,po=1;break;}
		
		for(int k=0;k<=m;++k)
			if(s[1]=='0')
			{
				int nj=min(j+1,n),nk=k;
				if(nj==n)nk+=n-1;
				else if(i+1==nj)nk+=i+1;
				else nk+=nj;
				if(nk<=m)
				{
					if(f[i][j][k][0])
						f[i+1][nj][nk][0]=1,g[i+1][nj][nk][0]={j,k,0,0};
					if(f[i][j][k][1])
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,1,0};
					if(f[i][j][k][0]&&nj==n)
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,0,0};
				}
				nj=0,nk=k;
				if(nk<=m)
				{
					if(f[i][j][k][0])
						f[i+1][nj][nk][0]=1,g[i+1][nj][nk][0]={j,k,0,1};
					if(f[i][j][k][1])
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,1,1};
					if(f[i][j][k][0]&&nj==n)
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,0,1};
				}
			}
			else 
			{
				int nj=0,nk=k;
				if(nj==n)nk+=n-1;
				else nk+=i+1;
				if(nk<=m)
				{
					if(f[i][j][k][0])
						f[i+1][nj][nk][0]=1,g[i+1][nj][nk][0]={j,k,0,0};
					if(f[i][j][k][1])
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,1,0};
					if(f[i][j][k][0]&&nj==n)
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,0,0};
				}
				nj=min(j+1,n),nk=k;
				if(nj==n)nk+=n-1;
				else nk+=i+1;
				if(nk<=m)
				{
					if(f[i][j][k][0])
						f[i+1][nj][nk][0]=1,g[i+1][nj][nk][0]={j,k,0,1};
					if(f[i][j][k][1])
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,1,1};
					if(f[i][j][k][0]&&nj==n)
						f[i+1][nj][nk][1]=1,g[i+1][nj][nk][1]={j,k,0,1};
				}
			}
	}
	if(!~pi){cout<<"Impossible\n";return;}
	int len=pi;
	while(pi)
	{
		auto [j,k,o,c]=g[pi][pj][pk][po];
		ans[len-pi+1]='0'+c;
		--pi,pj=j,pk=k,po=o;
	}
	for(int i=1;i<=len;++i)cout<<ans[i];
	cout<<"\n";
}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin>>c>>t;
	if(c<=3)while(t--)sub1::ATRI();
	else while(t--)sub2::ATRI();
	return 0;
}