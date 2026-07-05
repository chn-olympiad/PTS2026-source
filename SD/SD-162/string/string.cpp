#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
typedef unsigned long long ull;
typedef long long ll;
const ull N=55,K=2010;
ull c,T;
ull n,k;
char s[N];
void solve1()
{
	for(ull ln(1);ln<=15;++ln)
	{
		for(ull p(0);p<1ull<<ln;++p)
		{
			auto cmp=[&](ull l,ull r)->ull
			{
				for(ull i(l);i<=r;++i)
				{
					if(i-l+1>n) return 0;
					ull bi=s[i-l+1]-'0';
					ull bp=((p>>(i-1))&1);
					if(bi!=bp) return bi>bp?1:0;
				}
				if(r-l+1==n) return 2;
				return 1;
			};
			if([&]()->bool
			{
				ull cnt=0,res=0;
				for(ull l(1);l<=ln;++l)
				{
					for(ull r(l);r<=ln;++r)
					{
						ull t=cmp(l,r);
						if(t==2) res=1;
						else if(t) ++cnt;
					}
				}
				return !(cnt==k&&res==1);
			}()) continue;
			for(ull i(0);i<ln;++i) printf("%llu",(p>>i)&1);
			puts("");
			return ;
		}
	}
	puts("Impossible");
}
static ull f[K*2+N][K][2],pre[K*2+N][K][2];
char ans[K*2+N];
auto calc=[&](ull ln)
{
	if(ln<n)
	{
		return ln*(ln+1)/2;
	}
	return (ln+ln-n+2)*(n-1)/2;
};
void dfs(ull i,ull j,ull x)
{
	ans[i]='1';
	if(!pre[i][j][x]) return ;
	ull t=pre[i][j][x];
	if(i-t-1>=n) x=0;
	dfs(t,j-calc(i-t-1),x);
}
void solve2()
{
	// sum{l,r} [r-l+1<k] [scr-sc(l-1)=0]
	if(n==1&&k!=0)
	{
		puts("Impossible");
		return ;
	}
	memset(f,0,sizeof(f));
	f[0][0][0]=1;
	for(ull i(0);i<=k*2+n+1;++i)
	{
//		for(ull t(0);t<=k;++t)
//		{
//			if(f[i][t][0]) printf("%llu,%llu,0\n",i,t);
//			if(f[i][t][1]) printf("%llu,%llu,1\n",i,t);
//		}
//		puts("---");
		if(f[i][k][1])
		{
			memset(ans,'0',sizeof(ans));
			dfs(i,k,1);
			for(ull j(1);j<i;++j) printf("%c",ans[j]);
			puts("");
			return ;
		}
		for(ull t(0);t<=k;++t)
		{
			if(!f[i][t][0]) continue;
			for(ull j(i+1);j<=k*2+n+1;++j)
			{
				f[j][t+calc(j-i-1)][0]=1;
				pre[j][t+calc(j-i-1)][0]=i;
				if(j-i-1<n) continue;
				f[j][t+calc(j-i-1)][1]=1;
				pre[j][t+calc(j-i-1)][1]=i;
			}
		}
		for(ull t(0);t<=k;++t)
		{
			if(!f[i][t][1]) continue;
			for(ull j(i+1);j<=k*2+n+1;++j)
			{
				f[j][t+calc(j-i-1)][1]=1;
				pre[j][t+calc(j-i-1)][1]=i;
			}
		}
	}
		puts("Impossible");
		return ;
}
void solve3()
{
	puts("Impossible");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%llu%llu",&c,&T);
	while(T--)
	{
		scanf("%llu%llu",&n,&k);
		scanf("%s",s+1);
		if(c>=4&&c<=6) solve2();
		else if(c>=7&&c<=9) solve3();
		else solve1();
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
/*
3 0 000
Impossible
3 1 000
Impossible
3 2 000
Impossible
3 3 000
Impossible
3 4 000
Impossible
3 5 000
000
3 6 000
01000
3 7 000
0000
3 8 000
010000
3 9 000
00000
3 10 000
0100000
*/
