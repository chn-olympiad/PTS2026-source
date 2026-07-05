#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<random>
#include<vector>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define IV void
#define cht 998244353
#define her1 20081214
#define ull unsigned long long
#define mem(x,val) memset(x,val,sizeof x)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
using i64 = int;
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"

const int M = 300;
const i64 oo = 1e9;
const int maxn = 2e2+5;
const int maxk = 3e3+5;
bool cmin(i64&x,i64 val){return x>val?x=val,1:0;}
i64 n,k,nxt[maxn][2],cnt[maxn][2],sum[maxn][2],bd[maxn];

i64 f[80][maxn][maxk],L;char s[maxn];
i64 g[80][maxn][maxk];

i64 solf[80][maxn][maxk],solg[80][maxn][maxk],ansc[1000005],tot;
IV solve(){
	L=0;tot=0;
	n=read();k=read();
	scanf("%s",s+1);F(i,1,n)s[i]-='0';
	// cout<<n<<' '<<k<<endl;
	// F(i,1,n)putchar(s[i]+'0');puts("");

	while((L+1)*(L+2)/2<=k){
		L++;
	}
	// cout<<L<<endl;
	
	i64 now=0;
	F(i,2,n){
		while(now&&s[now+1]!=s[i])
			now=bd[now];
		if(s[now+1]==s[i])now++;
		bd[i]=now;
	}
	F(i,0,n){
		F(c,0,1){
			sum[i][c]=cnt[i][c]=0;
			i64 now=i,tmp=i;
			while(tmp){
				if(s[tmp+1]!=c){
					sum[i][c]+=tmp;
					if(c<s[tmp+1])cnt[i][c]++;
				}
				tmp=bd[tmp];
			}
			if(c<s[tmp+1])cnt[i][c]++;

			while(now&&s[now+1]!=c){
				now=bd[now];
			}
			if(s[now+1]==c){
				now++;
			}
			if(now==n)sum[i][c]+=n-1,now=bd[now];
			nxt[i][c]=now;
		}
	}

	// cout<<cnt[0][1]<<endl;
	// F(i,1,n)cout<<bd[i]<<' ';puts("");

	F(i,0,L){
		mem(f[i],0x3f);
		mem(g[i],0x3f);
	}
	f[0][0][0]=0;
	F(i,0,L)F(w,0,k)F(j,0,n-1)if(f[i][j][w]<oo){
		F(t,0,1){
			i64 ni=i+cnt[j][t],nw=w+sum[j][t];
			// if(!i&&!j&&!w&&t==1)cout<<ni<<' '<<nxt[j][t]<<' '<<nw+ni<<endl;
			if(nw+ni<=k&&ni<=L)
				if(cmin(f[ni][nxt[j][t]][nw+ni],f[i][j][w]+1))
					solf[ni][nxt[j][t]][nw+ni]=(n*((L+1)*w+i)+j)*2+t;
		}
	}
	F(j,0,n-1){
		i64 di=0,dw=0,now=j;

		F(_,1,n){
			i64 t=s[_];
			di+=cnt[now][t];
			dw+=sum[now][t];
			now=nxt[now][t];
		// if(j==1)cout<<"?"<<di<<' '<<dw<<' '<<now<<endl;
			
			dw+=di;
		}
		// if(j==1)cout<<di<<' '<<dw<<endl;
		F(i,0,L)F(w,0,k)if(w+dw+n*i<=k&&i+di<=L){
			// if(!i&&!j&&!w)cout<<i+di<<' '<<now<<' '<<w+dw+n*i<<endl;
			if(cmin(g[i+di][now][w+dw+n*i],f[i][j][w]+n))
				solg[i+di][now][w+dw+n*i]=((n*((L+1)*w+i)+j))*2;
		}
	}
	// cout<<g[2][0][3]<<endl;

	F(i,0,L)F(w,0,k)F(j,0,n-1)if(g[i][j][w]<oo){
		// if(i==2&&w==0&&j==3&&t==)cout<<
		F(t,0,1){
			i64 ni=i+cnt[j][t],nw=w+sum[j][t];
			if(nw+ni<=k&&ni<=L)
				if(cmin(g[ni][nxt[j][t]][nw+ni],g[i][j][w]+1))
					solg[ni][nxt[j][t]][nw+ni]=((n*((L+1)*w+i)+j)*2+t)*2+1;
		}
	}

	i64 Ans=oo,ni,nj,nw;
	F(j,0,n-1){
		i64 cc=0,now=j;
		while(now)cc+=now,now=bd[now];
		F(i,0,L)F(w,0,k)if(w+cc==k)
			if(cmin(Ans,g[i][j][w]))ni=i,nj=j,nw=w;
	}


	if(Ans==oo){
		puts("Impossible");
		return;
	}
	// printf("%d\n",Ans);
	while(solg[ni][nj][nw]&1){
		i64 t=solg[ni][nj][nw];t>>=1;
		// i64 li,lj,lw;

		ansc[++tot]=(t&1);t>>=1;
		nj=t%n;t/=n;
		ni=t%(L+1);t/=(L+1);
		nw=t;
	}
	{
		i64 t=solg[ni][nj][nw];t>>=1;

		nj=t%n;t/=n;
		ni=t%(L+1);t/=(L+1);
		nw=t;
		D(i,n,1)ansc[++tot]=s[i];
	}
	while(ni||nj||nw){
		i64 t=solf[ni][nj][nw];

		ansc[++tot]=(t&1);t>>=1;
		nj=t%n;t/=n;
		ni=t%(L+1);t/=(L+1);
		nw=t;
	}
	D(i,tot,1)putchar(ansc[i]+'0');
	puts("");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read();i64 T=read();
	// cout<<0<<' '<<T<<endl;
	while(T--)solve();return 0;
}