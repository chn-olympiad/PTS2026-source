#include<stdio.h>
#include<string.h>
#include<algorithm>
#include<array>
#define M 3005
using namespace std;
bool memst;
int C,n,k;
char s[M];
inline bool chk(int a,int S,int b,int T){
	if(a<b)
		return S<=(T>>(b-a));
	return S<(T<<(a-b));
}
inline void solve1(){
	int S=0;
	for(int i=1;i<=n;++i) S=S<<1|(s[i]-'0');
	for(int i=n;i<=15;++i){
		for(int j=0;j<(1<<i);++j){
			bool fl=0;
			for(int k=0;k<=i-n;++k){
				int v=j>>k&((1<<n)-1);
				if(v==S){fl=1;break;}
			}
			if(!fl) continue;
			int c=0;
			for(int k=0;k<i;++k) for(int l=1;l<=i-k;++l){
				int v=j>>k&((1<<l)-1);
				c+=chk(l,v,n,S);
			}
			if(c==k){
				for(int k=i-1;~k;--k) printf("%d",j>>k&1);
				puts("");
				return;
			}
		}
	}
	puts("Impossible");
}
int w[M],F[M];
inline void solve2(){
	if(n==1) return puts("Impossible"),void();
	for(int i=1;i<n;++i) w[i]=i*(i+1)/2;
	int p=n-1;
	while(w[p]<=k) ++p,w[p]=w[p-1]+n-1;
	memset(F,0x3f,k+1<<2);
	for(int i=n;i<p;++i) F[w[i]]=i;
	for(int i=1;i<=k;++i) for(int j=1;j<p&&w[j]<=i;++j)
		F[i]=min(F[i],F[i-w[j]]+j+1);
	if(F[k]>1e9) return puts("Impossible"),void();
	int c=k;
	while(1){
		bool fl=0;
		for(int i=1;i<p&&w[i]<=c;++i) if(F[c]==F[c-w[i]]+i+1){
			for(int j=0;j<i;++j) putchar('0');
			putchar('1'),fl=1;
			c-=w[i];break;
		}
		if(!fl) break;
	}
	for(int j=0;j<p;++j) if(w[j]==c){
		for(int k=0;k<j;++k) putchar('0');
	}
	puts("");
}
namespace TP{
int n,K,fa[205],to[205][2],c1[205][2],c2[205][2];
char res[700005];
int at,cj,ck;
int F[2005][155][255][2];
bool v[2005][155][255][2];
template<typename T> inline void upd(T &x,const T &y){if(x>y) x=y;}
bool fl=0;
void dfs(int i,int j,int k,int o){
	if(fl) return;
	if(i==K&&j==cj&&k==ck&&o){
		res[at+1]=0,puts(res+1);
		fl=1;
		return;
	}
	if(!(k<=n+80&&k+i<=K)) return;
	if(v[i][j][k][o]) return;
	v[i][j][k][o]=1;
	for(int p:{0,1}){
		int ni=i+k+c1[j][p]+c2[j][p];
		if(ni>K) continue;
		int nj=to[j][p],nk=k+c1[j][p],no=o|(to[j][p]==n);
		if(F[ni][nj][nk][no]==F[i][j][k][o]+1)
			res[++at]='0'+p,dfs(ni,nj,nk,no),--at;
	}
}
inline void solve(){
	for(int i=2,j=0;i<=n;++i){
		while(j&&s[j+1]!=s[i]) j=fa[j];
		if(s[j+1]==s[i]) ++j;
		fa[i]=j;
	}
	for(int i=0;i<=n;++i){
		for(int o:{0,1}){
			c1[i][o]=c2[i][o]=0;
			if(i<n&&s[i+1]=='0'+o) to[i][o]=i+1;
			else to[i][o]=i?to[fa[i]][o]:0;
			for(int j=i;;j=fa[j]) if(j<n){
				int t=s[j+1]-'0';
				if(o<t) ++c1[i][o];
				else if(o==t&&j+1<n) ++c2[i][o];
				if(!j) break;
			}
		}
	}
	memset(F,0x3f,sizeof F);
	F[0][0][0][0]=0;
	for(int i=0;i<K;++i) for(int j=0;j<=n;++j) for(int k=0;k<=n+80&&k+i<=K;++k) for(int o:{0,1}) if(F[i][j][k][o]<1e9){
		for(int p:{0,1}){
			int ni=i+k+c1[j][p]+c2[j][p],nk=k+c1[j][p];
			if(ni>K||nk>n+80) continue;
			upd(F[ni][to[j][p]][nk][o|(to[j][p]==n)],F[i][j][k][o]+1);
		}
	}
	int ans=2e9;
	cj=ck=-1;
	for(int j=0;j<=n;++j) for(int k=0;k<=n+80&&k<=K;++k) if(F[K][j][k][1]<ans)
		ans=F[K][j][k][1],cj=j,ck=k;
	if(ans>1e9) return puts("Impossible"),void();
	memset(v,0,sizeof v);
	fl=0,dfs(0,0,0,0);
}
}
inline void solve(){
	scanf("%d%d%s",&n,&k,s+1);
	bool fl=1;
	for(int i=1;i<=n;++i) fl&=s[i]=='0';
	if(fl) solve2();
	else{
		TP::n=n,TP::K=k;
		TP::solve();
	}
}
bool memed;
int main(){
	// fprintf(stderr,"MEM: %.2f Mib\n",abs(&memed-&memst)/1048576.0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;scanf("%d%d",&C,&T);
	while(T--) solve();
}