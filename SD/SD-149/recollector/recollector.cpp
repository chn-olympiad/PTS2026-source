#include<bits/stdc++.h>
#define rd read()
using namespace std;
int read(){
	int f=1,x=0;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return f*x;
}
const int mod=998244353;
int power(long long a,int b){
	long long ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return ans;
}
const int N=5e3+10;
int n;
vector<int>vc[N];
int fa[N],son[N],sz[N],top[N],dpt[N],lth[N];
long long al[N];
void dfs1(int u,int f){
	dpt[u]=dpt[f]+1;
	fa[u]=f;
	sz[u]=1;
	for(auto x:vc[u]){
		if(x==f) continue;
		dfs1(x,u);
		sz[u]+=sz[x];
		if(sz[son[u]]<sz[x]) son[u]=x;
	}
}
int id=0;
void dfs2(int u,int f){
	if(u==son[f]) top[u]=top[f];
	else top[u]=u;
	lth[u]=dpt[u]-dpt[top[u]]+1;
	if(son[u]) dfs2(son[u],u);
	else{
		int xl=u;
		int LLL=lth[u];
		while(xl==son[fa[xl]]){
			lth[xl]=LLL-lth[xl]+1;
			xl=fa[xl];
		}
		if(xl==top[u]) lth[xl]=lth[son[xl]]+1;
	}
	for(auto x:vc[u]){
		if(x==f||x==son[u]) continue;
		dfs2(x,u);
	}
}
void dfs3(int u,int f){
	for(auto it:vc[u]){
		if(it==f) continue;
		dfs3(it,u);
		al[u]+=lth[it];
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c=rd,t=rd;
	while(t--){
		long long ANS=0;
		n=rd;
		for(int i=1;i<=n;i++) vc[i].clear();
		memset(dpt,0,sizeof(dpt));
		memset(son,0,sizeof(son));
		memset(lth,0,sizeof(lth));
		memset(al,0,sizeof(al));
		for(int i=1;i<n;i++){
			int u=rd,v=rd;
			vc[u].emplace_back(v);
			vc[v].emplace_back(u); 
		}
		dfs1(1,1),dfs2(1,1),dfs3(1,1);
		for(int i=2;i<=n;i++){
			ANS+=1ll*(al[fa[i]]-lth[i])*power(al[fa[i]],mod-2)%mod*sz[i]%mod;
			ANS%=mod;
		}
		cout<<ANS<<'\n';
	}
	return 0;
}
//I can only understand T1 but I can't solve any question expect the first question of 1.in!
//!f!*!*!*!
//The answer must be wrong(bushi 
//why 117/20
//It must be 57/10!!!
//Where the 3/20 come from!!!
//**********************************
//Where the wrong answer come from!!!I've read the pdf for 1e9 times!!!
//Where is the explain of the f***ing answer!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//8pts +-+
//      ¦È(¨p¨‰~¨‰)¨s 
//     -+-
