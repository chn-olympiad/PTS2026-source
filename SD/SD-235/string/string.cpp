#include<bits/stdc++.h>
#define gt getchar
#define pt putchar
#define fst first
#define scd second
#define pb push_back
#define eb emplace_back
#define SZ(s) ((int)s.size())
#define all(s) s.begin(),s.end()
typedef long long ll;
typedef double db;
typedef long double ld;
typedef unsigned long long ull;
typedef unsigned int uint;
const int N=55;
const int M=2005;
const int inf=1e9;
using namespace std;
typedef pair<int,int> pii;
template<class T,class I> inline bool chkmax(T &a,I b){return a<b?a=b,1:0;}
template<class T,class I> inline bool chkmin(T &a,I b){return a>b?a=b,1:0;}
inline bool __(char ch){return ch>=48&&ch<=57;}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gt();
	while(!__(ch)) sgn|=(ch=='-'),ch=gt();
	while(__(ch)) x=(x<<1)+(x<<3)+(ch&15),ch=gt();
	if(sgn) x=-x;
}
template<class T,class ...I> inline void read(T &x,I &...x1){
	read(x);
	read(x1...);
}
template<class T> inline void print(T x){
	static char stk[70];short top=0;
	if(x<0) pt('-');
	do{stk[++top]=((x<0)?(-(x%10)+48):(x%10+48)),x/=10;}while(x);
	while(top) pt(stk[top--]);
}
template<class T> inline void printsp(T x){
	print(x);
	putchar(' ');
}
template<class T> inline void println(T x){
	print(x);
	putchar('\n');
}
bool Mbg;
int c,T,n,m,nxt[N],stp[N],f[N][M*M/2][2],g[N][M*M/2][2],id[M][M]; 
pii tr[N][2],Dec[M*M/2];
char s[N],t[M];
inline void solve(){
	read(n,m);
	scanf("%s",s+1);
	int now=0;
	for(int i=2;i<=n;++i){
		while(now&&s[now+1]!=s[i]) now=nxt[now];
		if(s[now+1]==s[i]) now++;
		nxt[i]=now;
	}
	for(int i=0;i<=n;++i){
		stp[i]=0;
		for(int j=i;j;j=nxt[j]) if(j<n) stp[i]++;
		for(int c:{0,1}){
			tr[i][c]={0,0};
			int u=i;
			while(u&&s[u+1]-48!=c) u=nxt[u];
			if(s[u+1]-48==c) u++;
			tr[i][c].fst=u;
			for(int j=i;;j=nxt[j]){
				if(j<n) tr[i][c].scd+=(c<s[j+1]-48);
				if(!j) break;
			}
		}
	}
	int tot=0;
	for(int i=0;i<=m;++i) for(int j=0;j<=i;++j) id[i][j]=++tot,Dec[tot]={i,j};
	for(int i=0;i<=n;++i) for(int j=0;j<=m;++j) for(int k=0;k<=j;++k) for(int o:{0,1}) f[i][id[j][k]][o]=1e9;
	f[0][id[0][0]][0]=0;
	for(int j=0;j<=m;++j){
		for(int _:{0,1}){
			for(int i=0;i<=n;++i){
				for(int k=0;k<=j;++k){
					for(int o:{0,1}){
						if(f[i][id[j][k]][o]==1e9) continue;
						for(int c:{0,1}){
							int u=tr[i][c].fst,w=tr[i][c].scd;
							if(j+k+w+stp[u]<=m&&chkmin(f[u][id[j+k+w+stp[u]][k+w]][o|(u==n)],f[i][id[j][k]][o]+1)) g[u][id[j+k+w+stp[u]][k+w]][o|(u==n)]=i*4+c*2+o;
						}
					}
				}
			}
		}
	}
	array<int,4> ans={inf,inf,inf,inf};
	for(int i=0;i<=n;++i) for(int j=0;j<=m;++j) chkmin(ans,array<int,4>{f[i][id[m][j]][1],i,id[m][j],1});
	int len=ans[0];
	if(len==1e9) return printf("Impossible\n"),void();
	while(ans[0]){
		int u=ans[1],q=ans[2],j=Dec[q].fst,k=Dec[q].scd,o=ans[3],i=g[u][q][o]/4,c=g[u][q][o]/2%2,no=g[u][q][o]%2,w=tr[i][c].scd;
		j-=k+stp[u],k-=w,u=i,o=no,t[ans[0]--]=c+48,ans={ans[0],u,id[j][k],o};
	}
	for(int i=1;i<=len;++i) pt(t[i]);
	pt('\n');
}
bool Med;
#define file(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
signed main(){
	file("string");
	fprintf(stderr,"%.3f MB\n",(&Mbg-&Med)/1048576.0);
	db ti=clock();
	read(c,T);
	while(T--) solve();
	fprintf(stderr,"%.3f s\n",(clock()-ti)/CLOCKS_PER_SEC);
	return 0;
}
