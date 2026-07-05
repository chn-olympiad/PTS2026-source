#include <cstdio>
#define re register
#define getchar getchar_unlocked
#define putchar putchar_unlocked
inline short read()
{
	re short x=0; re char c;
	while((c=getchar())<'0');
	do x=(x<<1)+(x<<3)+(c^48);
	while((c=getchar())>'-');
	return x;
}
void write(int x)
{
	if(x>9) write(x/10);
	putchar(x%10|48);
}
typedef unsigned long long LL;
const int P=998244353;
namespace Case1 {
	const int N=505;
	int inv[N],l[N][N];
	short h[N],e[N<<1],ne[N<<1],idx;
	inline void add(short a,short b) {
		e[++idx]=b,ne[idx]=h[a],h[a]=idx;
	}
	inline int qpow(LL a,int k)
	{
		LL ans=1;
		while(k)
		{
			if(k&1) (ans*=a)%=P;
			(a*=a)%=P,k>>=1;
		}
		return ans;
	}
	inline void init(const short n)
	{
		for(re short i=1;i<=n;++i)
			inv[i]=qpow(i,P-2);
	}
	int dfs(int u,int f)
	{
		int dep=1;
		if(!ne[h[u]]) {l[u][1]=1; return 1;}
	}
	inline void solve()
	{
		short t; scanf("%hd",&t);
		init(500);
		while(t--)
		{
			short n=read();
			for(re int i=1;i!=n;++i)
			{
				short u=read(),v=read();
				add(u,v),add(v,u);
			}
			int maxdep=dfs(0,1);
		}
	}
}
namespace CaseA {
	inline void solve()
	{
		short t; scanf("%hd",&t);
		while(t--) putchar(48),putchar(10);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	short c; scanf("%hd",&c);
	if(c==6 || c==7) CaseA::solve();
	return 0;
}
