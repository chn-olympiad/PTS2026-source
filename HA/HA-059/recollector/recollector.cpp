#include<bits/stdc++.h>
using namespace std;

//#define int long long
//#define int unsigned long long
#define int __int128
const int MOD=998244353;
const int N=5010;

namespace IO{
	inline int read(){ int x=0,f=1; char ch=getchar(); while(ch<'0'||ch>'9'){ if(ch=='-') f=-1; ch=getchar(); } while(ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar(); return x*f; }
	inline void write(int x){ if(x<0) putchar('-'),x=-x; if(x>9) write(x/10); putchar(x%10+'0'); }
}using namespace IO;

int test_case;

namespace code{
	int n,ans;
	
	int qpow(int x,int y){
		int res=1;
		while(y){
			if(y&1) res=res*x%MOD;
			x=x*x%MOD,y>>=1;
		}
		return res;
	}
	
	int head[N],tot=1;
	struct Edge{
		int ver,next;
	}t[N<<1];
	void add(int x,int y){
		t[++tot].ver=y,t[tot].next=head[x],head[x]=tot;
	}
	
	int fa[N],lz[N],lm[N],pz[N],pm[N],ez[N],em[N],ansz,ansm;
	void dfs1(int x){
//		write(x),putchar('\n');
		lz[x]=1,lm[x]=1;
		int totlz=0,totlm=1;
		for(int i=head[x];i;i=t[i].next){
			int y=t[i].ver;
			if(y==fa[x]) continue;
			fa[y]=x;
			dfs1(y);
			int nowz=totlz,nowm=totlm;
			totlm=lm[y]*nowm,totlz=lm[y]*nowz+nowm*lz[y];
			int nowg=__gcd(totlm,totlz);
			totlm/=nowg,totlz/=nowg;
		}
		for(int i=head[x];i;i=t[i].next){
			int y=t[i].ver;
			if(y==fa[x]) continue;
			pz[y]=lz[y]*totlm,pm[y]=lm[y]*totlz;
			int nowg=__gcd(pz[y],pm[y]);
			pz[y]/=nowg,pm[y]/=nowg;
			int nowlz=lz[x],nowlm=lm[x];
			lz[x]=pz[y]*lz[y]*nowlm+nowlz*pm[y]*lm[y],lm[x]=pm[y]*lm[y]*nowlm;
			nowg=__gcd(lz[x],lm[x]);
			lz[x]/=nowg,lm[x]/=nowg;
		}
	}
	void dfs2(int x){
//		putchar('#'),write(x),putchar('\n');
		for(int i=head[x];i;i=t[i].next){
			int y=t[i].ver;
			if(y==fa[x]) continue;
			em[y]=pm[y]*em[x],ez[y]=pm[y]*ez[x]+em[x]*(pm[y]-pz[y]);
			int nowg=__gcd(em[y],ez[y]);
			em[y]/=nowg,ez[y]/=nowg;
			int nowz=ansz,nowm=ansm;
			ansm=nowm*em[y],ansz=nowm*ez[y]+nowz*em[y];
			nowg=__gcd(ansz,ansm);
			ansz/=nowg,ansm/=nowg;
			dfs2(y);
		}
	}
	
	void init(){
		ans=ansz=0,tot=ansm=1;
		for(int i=1;i<=n;++i) head[i]=fa[i]=lz[i]=lm[i]=pz[i]=pm[i]=ez[i]=em[i]=0;
		em[1]=1;
	}

	void solve(){
		n=read();
		init();
		for(int i=1;i<n;++i){
			int x=read(),y=read();
			add(x,y),add(y,x);
		}
		dfs1(1);
		dfs2(1);
		ans=ansz%MOD*qpow(ansm,MOD-2)%MOD;
		write(ans),putchar('\n');
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	test_case=read();
	int T=read();
	while(T--) code::solve();
	return 0;
}
