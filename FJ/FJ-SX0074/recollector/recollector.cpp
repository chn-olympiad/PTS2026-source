#include<bits/stdc++.h>
#define LL long long
using namespace std;
const int mod=998244353;
inline LL read(){
	LL x=0;
	bool t=0;
	char ch=getchar();
	while(ch<'0'||ch>'9')t|=(ch=='-'),ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return t?-x:x;
}
//duoce qingkong!!!
LL qpow(LL a,int b){
	LL res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
const int N=5005;
int cs,T;
int n;
vector<int>G[N];
LL inv[N];
LL f[N][N],g[N][N],h[N][N],b[N],c[N];
int fa[N],l[N],sl[N],pl[N];
void DFS(int u,int pre){
	fa[u]=pre;
	l[u]=0;
	for(int v:G[u]){
		if(v==pre)continue;
		DFS(v,u);
		l[u]=max(l[u],l[v]);
	}
	l[u]++;
}
int son[N];
void DFS2(int u){
	int tot=0;
	for(int v:G[u]){
		if(v==fa[u])continue;
		DFS2(v);
	}
	for(int v:G[u]){
		if(v==fa[u])continue;
		son[++tot]=v;
	}
	son[tot+1]=0;
	if(!tot){
		f[u][1]=1;
		return ;
	}
	int ls;
	g[0][0]=1;
	for(int i=1;i<=tot;i++){
		int v=son[i];
		pl[v]=pl[son[i-1]]+l[v];
		ls=pl[v];
		for(int pre=1;pre<=ls;pre++){
			for(int len=1;len<=l[v];len++){
				(g[v][pre]+=f[v][len]*g[son[i-1]][pre-len]%mod)%=mod;
			}
		}
	}
	h[0][0]=1;
	for(int i=tot;i>=1;i--){
		int v=son[i];
		sl[v]=sl[son[i+1]]+l[v];
		ls=sl[v];
		for(int suf=1;suf<=ls;suf++){
			for(int len=1;len<=l[v];len++){
				(h[v][suf]+=f[v][len]*h[son[i+1]][suf-len]%mod)%=mod;
			}
		}
	}
	for(int i=1;i<=tot;i++){
		int v=son[i];
		for(int j=0;j<=n;j++)c[j]=0;
		for(int pre=0;pre<=pl[v]-l[v];pre++){
			for(int suf=0;suf<=sl[v]-l[v];suf++){
				(c[pre+suf]+=g[son[i-1]][pre]*h[son[i+1]][suf]%mod)%=mod;
			}
		}
		for(int len=1;len<=l[v];len++){
			
			for(int s=len;s<=ls;s++){
				LL p1=f[v][len]*c[s-len]%mod;
				LL p2=len*inv[s]%mod;
				(b[v]+=p1*p2%mod)%=mod;
				(f[u][len+1]+=p1*p2%mod)%=mod;
			}
			
			/*
			for(int pre=0;pre+len<=ls;pre++){
				for(int suf=0;suf+len+pre<=ls;suf++){
					LL p1=f[v][len]*g[son[i-1]][pre]%mod*h[son[i+1]][suf]%mod;
					int s=suf+len+pre;
					LL p2=len*inv[s];
					(b[v]+=p1*p2%mod)%=mod;
					(f[u][len+1]+=p1*p2%mod)%=mod;
				}
			}*/
		}
	}
}
void init(){
	for(int i=1;i<=n;i++)G[i].clear();
	for(int i=0;i<=n+1;i++){
		b[i]=0;
		sl[i]=0;
		pl[i]=0;
		inv[i]=qpow(i,mod-2);
		for(int j=0;j<=n+1;j++){
			f[i][j]=0;
			h[i][j]=0;
			g[i][j]=0;
		}
	}
}
void print(){
	cout<<"begin: \n";
	for(int i=1;i<=n;i++){
		cout<<"id: "<<i<<' '<<l[i]<<' '<<b[i]<<' ';
		for(int j=0;j<=l[i];j++){
			cout<<f[i][j]<<' ';
		}
		cout<<endl;
	}
	cout<<"end\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cs=read();
	T=read();
	//cout<<qpow(3,mod-2)<<' '<<2*qpow(3,mod-2)%mod<<endl;
	while(T--){
		n=read();
		init();
		for(int i=1,x,y;i<n;i++){
			x=read();
			y=read();
			G[x].push_back(y);
			G[y].push_back(x);
		}
		DFS(1,0);
		DFS2(1);
		//print();
		LL res=0;
		for(int i=1;i<=n;i++){
			int p=i;
			while(p!=1){
				(res+=1-b[p]+mod)%=mod;
				p=fa[p];
			}
		}
		cout<<res<<'\n';
	}
	return 0;
}
/*
f[i] g[i]

f[u]=sum(g[v]f[v])+1;

B:cout<<0

*/