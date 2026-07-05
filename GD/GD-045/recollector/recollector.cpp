#include<algorithm>
#include<iostream>
#include<assert.h>
#include<cstring>
#include<cstdlib>
#include<vector>
#include<cstdio>
#include<bitset>
#include<queue>
#include<ctime>
#include<cmath>
#include<map>
#include<set>
#define infile(filename) freopen(filename".in","r",stdin)
#define outfile(filename) freopen(filename".out","w",stdout)
#define usefile(filename) infile(filename),outfile(filename)
using namespace std; typedef long long ll; typedef unsigned long long ull; typedef __int128 I;
inline char gc() { static const int BUF=1<<20; static char ch[BUF]={},*l=ch,*r=ch; return (l==r&&(r=(l=ch)+fread(ch,1,BUF,stdin),l==r))?EOF:*l++; }
template <typename T> void read(T &a) { static char ch,fushu; a=fushu=0; do ch=gc(); while(ch!='-'&&(ch<48||ch>57)); if(ch=='-') fushu=1,ch=gc(); do a=(a<<1)+(a<<3)+(ch^48),ch=gc(); while(ch>47&&ch<58); if(fushu) a=-a; return ; }
template <typename T,typename ...Args> void read(T &a,Args &...args) { read(a),read(args...); }
template <typename T> void ckmax(T &a,T b) { if(a<b) a=b; }
template <typename T> void ckmin(T &a,T b) { if(b<a) a=b; }
const int N=5009,moder=998244353;
int add(int x,int y) { return x+y>=moder?x+y-moder:x+y; } int Add(int &x,int y) { return x=x+y>=moder?x+y-moder:x+y; }
int sub(int x,int y) { return x<y?x-y+moder:x-y; } int Sub(int &x,int y) { return x=x<y?x-y+moder:x-y; }
int kuai(int a,int b) { ull rey=1,temp=a; for(;b;b>>=1) { if(b&1) rey=rey*temp%moder; temp=temp*temp%moder; } return rey; }
// bool ST;
int TID,T,n,fa[N]={},f[N][N]={},h[N]={},inv[N]={},ans=0,sz[N]={}; vector<int> G[N];
int F[N]={},oldF[N]={},tmp[N]={};
// bool ED;
void setup(int x) {
	auto its=G[x].begin();
	while(its!=G[x].end()) {
		if(*its==fa[x]) {
			G[x].erase(its);
			break;
		}
		++its;
	}
	h[x]=sz[x]=1;
	for(auto y:G[x]) if(y!=fa[x])
		fa[y]=x,setup(y),ckmax(h[x],h[y]+1),sz[x]+=sz[y];
	return ;
}
void dfs(int x) {
	int i,j,sh=0;
	memset(f[x],0,(h[x]+1)<<2);
	if(h[x]==1) {
		f[x][1]=1;
		return ;
	}
	for(auto y:G[x]) dfs(y);
	F[0]=1;
	for(auto y:G[x]) {
		memcpy(oldF,F,(sh+1)<<2);
		memset(F,0,(sh+1+h[y])<<2);
		for(i=0;i<=sh;++i) if(oldF[i])
			for(j=0;j<=h[y];++j)
				F[i+j]=(F[i+j]+(ull)oldF[i]*f[y][j])%moder;
		sh+=h[y];
	}
	// printf("F[%d]: ",x); for(i=0;i<=sh;++i) printf("%d ",F[i]); printf("\n");
	for(auto y:G[x]) {
		int lw=0,t;
		while(lw<=h[y]&&!f[y][lw]) ++lw;
		assert(lw<=h[y]);
		t=kuai(f[y][lw],moder-2);
		for(i=0;i<=sh-h[y];++i) {
			tmp[i]=F[i+lw];
			for(j=lw+1;j<=h[y]&&j<=i+lw;++j)
				Sub(tmp[i],(ull)tmp[i+lw-j]*f[y][j]%moder);
			tmp[i]=(ull)tmp[i]*t%moder;
		}
		// printf("tmp[%d]: ",y); for(i=0;i<=sh-h[y];++i) printf("%d ",tmp[i]); printf("\n");
		for(i=0;i<=sh-h[y];++i) if(tmp[i]) {
			for(j=lw;j<=h[y];++j) {
				// printf("  ans+=%llu\n",(ull)tmp[i]*f[y][j]%moder*(j*sz[y])%moder*inv[i+j]%moder);
				Add(ans,(ull)tmp[i]*f[y][j]%moder*(j*sz[y])%moder*inv[i+j]%moder);
				Add(f[x][j+1],(ull)tmp[i]*f[y][j]%moder*j%moder*inv[i+j]%moder);
			}
		}
	}
	// printf("f[%d]: ",x); for(i=0;i<=h[x];++i) printf("%d ",f[x][i]); printf("\n");
	return ;
}
int main()
{
	usefile("recollector");
	int i,x,y;
	// cerr<<"Use memory: "<<((&ED)-(&ST))/1048576.0<<"MiB"<<endl;
	read(TID,T);
	loop : --T;
	read(n);
	for(i=1;i<=n;++i) vector<int>().swap(G[i]);
	for(i=1;i<n;++i) read(x,y),
		G[x].push_back(y),
		G[y].push_back(x);
	inv[0]=inv[1]=1;
	for(i=2;i<=n;++i) inv[i]=(ull)(moder-moder/i)*inv[moder%i]%moder;
	setup(1);
	// printf("h: "); for(i=1;i<=n;++i) printf("%d ",h[i]); printf("\n");
	ans=0,dfs(1);
	ans=sub(0,ans); for(i=2;i<=n;++i) Add(ans,sz[i]);
	printf("%d\n",ans);
	if(T) goto loop;
	// cerr<<"Use time: "<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	return 0;
}