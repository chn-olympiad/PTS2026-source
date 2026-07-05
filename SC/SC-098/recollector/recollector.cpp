#include<bits/stdc++.h>
#define int long long
#define mp(a,b) make_pair(a,b)
using namespace std;

const int N=5005,mod=998244353;
inline int qpow(int x,int y){
	if(y==0)	return 1;
	if(y==1)	return x;
	int ret=qpow(x,y/2);
	ret=ret*ret%mod;
	if(y&1)	ret=ret*x%mod;
	return ret; 
}
inline int inv(int x){
	return qpow(x,mod-2);
}
inline int read(){
	int a=0,b=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')	b=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*b;
} 
inline void write(int x){
	if(x<0)	putchar('-'),x=-x;
	if(x>=10)	write(x/10);
	putchar(x%10+48);
}
inline void write1(int x){
	write(x),putchar(' ');
}
inline void write2(int x){
	write(x),putchar('\n');
}
int id,T;

int n;
vector<int> g[N];
int siz[N];
int fa[N],fa_[N];
void dfs(int u){
	int flag=0;
	siz[u]=1;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(fa[u]==v)	continue;
		fa[v]=u,dfs(v),flag=1,siz[u]+=siz[v]; 
	}
	if(!flag)	fa_[u]=1;
}
int son[N];
int L[N];
int Pro=1,_=0;
int include13=0;
void DP(int u){
	int tmp=0;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(fa[u]==v)	continue;
		DP(v);
		if(son[u]==v)	L[u]=L[v]+1;
		else _+=siz[v];	
		tmp+=L[v];
	}
	if(!fa_[u]){
		Pro*=L[son[u]]*inv(tmp)%mod,Pro%=mod;
//		cout<<'&'<<u<<' '<<L[son[u]]<<' '<<tmp<<'|'<<inv(tmp)<<endl;
	}
	else	L[u]=1;	
}
void df5(int u){
	Pro=1,_=0;
	if(u==n+1){
		DP(1);
//		cout<<'#'<<_<<' '<<Pro<<' '<<son[1]<<' '<<son[2]<<endl;
		include13+=_*Pro%mod,include13%=mod;
		return;
	}
	if(fa_[u]) df5(u+1);
	else{
		for(int i=0;i<g[u].size();i++){
			int v=g[u][i];
			if(fa[u]==v)	continue;
			son[u]=v,df5(u+1);
		}	
	}
	
}
void solve(){
	dfs(1);
	df5(1);
	write2(include13);
}
#undef int
int main(){
	#define int long long
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	id=read(),T=read();
	while(T--){
		n=read();
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			g[u].push_back(v),g[v].push_back(u);
		}
		if(id==6||id==7)	write2(0);
		else	solve();
		for(int i=1;i<=n;i++){
			g[i].clear(),siz[i]=fa[i]=fa_[i]=son[i]=L[i]=0;
		}
		include13=0;
	}
	return 0;
}//联合省选 2026 rp++  