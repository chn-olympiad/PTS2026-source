#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return x;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[cnt++]=x%10+'0',x/=10;c[cnt++]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
const int N=5e3+10,MOD=998244353;
struct chain_forward_star{int nxt,to;}edge[N<<1];
int f[N][N],f1[N][N],f2[N][N],l[N],r[N],g[N],head[N],P[N],E[N],dep[N],inv[N],n,m,T,Tid,ecnt;
//f1:\sum pre f_v f2:\sum suf f_v
//f:E of l_u
inline void add(int u,int v){edge[++ecnt]={head[u],v},head[u]=ecnt;}
inline void pls(int&a,int b){a+=b;if(a>=MOD) a-=MOD;}
inline void sub(int&a,int b){a-=b;if(a<0) a+=MOD;}
ll qpow(ll a,ll b){ll res=1;while(b){if(b&1) res=res*a%MOD;a=a*a%MOD,b>>=1;}return res;}
void merge(int*a,int*b,int n,int m,int*c){
	for(int i=0;i<=n+m;i++) c[i]=0;
	for(int i=0;i<=n;i++){
		for(int j=0;j<=m;j++) pls(c[i+j],1ll*a[i]*b[j]%MOD);
	}
}
void dfs1(int u,int pre){
	dep[u]=1;
	vector<int>vec;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v==pre) continue;
		dfs1(v,u),vec.emplace_back(v);
		dep[u]=max(dep[u],dep[v]+1);
	}
	int len=vec.size();
	if(!len){f[u][1]=1;return;}
	l[0]=0,f1[0][0]=1;
	for(int i=1;i<=len;i++){
		int v=vec[i-1];
		l[i]=l[i-1]+dep[v];
		merge(f1[i-1],f[v],l[i-1],dep[v],f1[i]);
	}
	r[len+1]=0,f2[len+1][0]=1;
	for(int i=len;i>=1;i--){
		int v=vec[i-1];
		r[i]=r[i+1]+dep[v];
		merge(f2[i+1],f[v],r[i+1],dep[v],f2[i]);
	}
	for(int j=0;j<=dep[u];j++) f[u][j]=0;
	for(int i=1;i<=len;i++){
		int v=vec[i-1];
		merge(f1[i-1],f2[i+1],l[i-1],r[i+1],g);
		for(int j=1;j<=dep[v];j++){
			for(int k=0;k<=l[i-1]+r[i+1];k++){
				int p=1ll*inv[j+k]%MOD*j%MOD*g[k]%MOD*f[v][j]%MOD;
				pls(f[u][j+1],p),pls(P[v],p);
			}
		}
	}
}
void Furry_Valerain(int u,int pre){
	E[u]=(1ll*E[pre]*P[u]%MOD+1ll*(E[pre]+1)*(1-P[u]+MOD)%MOD)%MOD;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v!=pre) Furry_Valerain(v,u);
	}
}
void Sexy_Foxy(){
	read(n);
	for(int i=1;i<=n;i++) head[i]=0;
	ecnt=0;
	for(int x,y,t=n;--t;){
		read(x),read(y);
		add(x,y),add(y,x);
	}
	for(int i=1;i<=n;i++) P[i]=0;
	P[1]=1;
	dfs1(1,0),Furry_Valerain(1,0);
	int ans=0;
	for(int i=1;i<=n;i++) pls(ans,E[i]);
	write(ans,'\n');
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(Tid),read(T);
	inv[1]=1;
	for(int i=2;i<=N-10;i++) inv[i]=1ll*inv[MOD%i]*(MOD-MOD/i)%MOD;
	while(T--) Sexy_Foxy();
	fclose(stdin);fclose(stdout);
	return 0;
}
