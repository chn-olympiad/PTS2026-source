#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=3e3+10;
LL lim,n,k,mn;
char s[N],t[N];
pair<int,int> cnt(char *t,LL m)
{
	LL res=0,T=0;
	for(int i=1;i<=m;i++)
	{
		bool tag=0;
		for(int j=i,x=1;j<=m&&(x<=n||x>n&&tag);j++,x++)
		{
			if(tag) res++;
			else
			{
				if(s[x]==t[j]) res+=(x<n),T|=(x==n);
				else
				{
					if(t[j]<s[x]) tag=1,res++;
					else break;
				}
			}
		}
	}
	return {res,T};
}
namespace SOL1
{
	void solve()
	{
		for(int len=n;len<=15;len++)
		{
			for(int s=0;s<(1<<len);s++)
			{
				t[len+1]=0;
				for(int i=1;i<=len;i++) t[i]=(s>>i-1&1)+'0';
				auto x=cnt(t,len);
				if(x.second&&x.first==k) return printf("%s\n",t+1),void();
			}
		}
		printf("Impossible\n");
	}
}
namespace SOL2
{
	LL f[N],g[N];
	void solve()
	{
		for(int i=1;i<=k;i++)
		{
			f[i]=121111111111,g[i]=0;
			for(LL j=1,x=0;x<=i;j++)
			{
				x+=min(j,n-1);
				if(x>i) break;
				LL val=f[i-x]+j+1;
				if(val<f[i]) f[i]=val,g[i]=x;
			}
		}
		int m=0;
		for(int i=k;i;i-=g[i])
		{
			for(int j=1;j<=f[i]-f[i-g[i]]-1;j++) t[++m]='0';
			t[++m]='1';
		}
		m--;
		printf("%s\n",t+1);
	}
}
namespace SOL3
{
	bool f[100][N][2];
	pair<int,int> g[100][N][2];
	void upd(bool &f,pair<int,int> &g,bool x,pair<int,int> y)
	{
		if(x) f=x,g=y;
	}
	void con(LL m,LL dif,LL num)
	{
		LL tot=0;
		for(int i=m;i;)
		{
			auto x=g[i][dif][num];
			for(int j=1;j<=x.first;j++) t[++tot]=num+'0';
			i-=x.first,dif=x.second,num^=1;
		}
//		reverse(t+1,t+tot+1);
		t[tot+1]=0;
		printf("%s\n",t+1);
	}
	void solve()
	{
		memset(f,0,sizeof(f));
		f[0][0][0]=1;
		f[0][0][1]=1;
		for(int i=1;i<=100;i++)
		{
			for(int j=0;j<=2000;j++)
			{
				for(int p=1,x=0;p<=i;p++)
				{
					x+=max(0ll,p-n+1);
					if(j>=x)
					{
						if(g[i-p][j-x][0].first!=i-p||(p>=n))
							upd(f[i][j][1],g[i][j][1],f[i-p][j-x][0],{p,j-x});
						
					}
					upd(f[i][j][0],g[i][j][0],f[i-p][j][1],{p,j});
				}
			}
			if(i*(i+1)/2<k) continue;
			if(f[i][(i+1)*i/2-k][0]) return con(i,(i+1)*i/2-k,0);
			if(f[i][(i+1)*i/2-k][1]) return con(i,(i+1)*i/2-k,1);
		}
		printf("Impossilbe\n");
	}
}
void solve()
{
	scanf("%lld%lld%s",&n,&k,s+1);
	mn=cnt(s,n).first;
	if(mn>k) return printf("Impossible\n"),void();
	if(lim<=3) return SOL1::solve();
	if(lim<=6) return SOL2::solve();
	if(lim<=9) return SOL3::solve();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	LL T; scanf("%lld%lld",&lim,&T);
	while(T--) solve();
	return 0;
}
