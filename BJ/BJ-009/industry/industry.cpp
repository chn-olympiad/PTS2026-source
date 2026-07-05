#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define SZ(x) ((int)x.size())
#define F(i,a,b) for(int i=(a),i##end=(b);i<=i##end;++i)
#define dF(i,a,b) for(int i=(a),i##end=(b);i>=i##end;--i)
#define inf 1000000000
#define infll 1000000000000000000ll
using namespace std;
void fre(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
}
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
bool ST;
const int maxn=100005;
int testid,n,zsy;
vector<int>g[maxn];
int dfn[maxn],tim,rev[maxn],fa[maxn],dep[maxn];
void dfs(int u){
	rev[dfn[u]=++tim]=u,dep[u]=dep[fa[u]]+1;
	for(int&v:g[u])if(v^fa[u])fa[v]=u,dfs(v);
}
int st[20][maxn];
int cmp(int x,int y){ return dep[x]<dep[y]?x:y; }
int lca(int u,int v){
	if(u==v)return u;
	if((u=dfn[u])>(v=dfn[v]))swap(u,v);
	int t=__lg(v-u++);
	return cmp(st[t][u],st[t][v-(1<<t)+1]);
}
int dis(int u,int v){ return dep[u]+dep[v]-(dep[lca(u,v)]<<1); }
vector<int>seq[maxn],nxt;
int f[maxn];
void solve(){
	cin>>n;
	F(_,1,n-1){ int u,v;cin>>u>>v,g[u].push_back(v),g[v].push_back(u); }
	dfs(1);
	if(testid==1){
		int rt=0;
		F(i,1,n)if(SZ(g[i])==n-1)rt=i;
		auto rk=[&](int x,int y){
			if(x==y)return 1;
			if(x==rt)return 2;
			if(y==rt)return 2;
			return 3;
		};
		auto getpath=[&](int s,int t){
			vector<int>res;
			if(dep[s]<dep[t])swap(s,t);
			while(dep[s]>dep[t])res.push_back(s),s=fa[s];
			while(s!=t)res.push_back(s),res.push_back(t),s=fa[s],t=fa[t];
			res.push_back(s);
			return res;
		};
		cin>>zsy;
		F(_,1,zsy){
			int s,t,op1,op2,k;cin>>s>>t>>op1>>op2>>k;
			vector<int>A=op1?getpath(s,t):getpath(s,s);
			vector<int>B=op2?getpath(s,t):getpath(t,t);
			int ans=0;
			for(int&i:A)for(int&j:B)if(rk(i,j)<=k)++ans;
			cout<<ans<<'\n';
		}
		return;
	}
	F(i,1,n)st[0][i]=fa[rev[i]];
	F(j,1,__lg(n))F(i,1,n-(1<<j)+1)st[j][i]=cmp(st[j-1][i],st[j-1][i+(1<<(j-1))]);
	cin>>zsy;
	F(_,1,zsy){
		int s,t,op1,op2,k;cin>>s>>t>>op1>>op2>>k;
		if(k==1){
			if(op1&&op2)cout<<(dis(s,t)+1)<<'\n';
			else if(!op1&&!op2)cout<<(s==t)<<'\n';
			else cout<<1<<'\n';
			continue;
		}
		F(i,1,n)seq[i].clear();
		auto dfs=[&](auto&self,int u,int fa)->void{
			f[u]=0;
			for(int&v:g[u])if(v^fa){
				self(self,v,u),chkmax(f[u],f[v]+1);
				nxt.clear();
				for(int p=0,q=0;p<SZ(seq[u])||q<SZ(seq[v]);){
					if(p<SZ(seq[u])&&(q==SZ(seq[v])||seq[u][p]>seq[v][q]))nxt.push_back(seq[u][p++]);
					else nxt.push_back(seq[v][q++]);
				}
				nxt.swap(seq[u]);
			}
			seq[u].insert(seq[u].begin(),f[u]);
		}; dfs(dfs,s,0);
		auto cmp=[&](int x,int y){ return seq[x]>seq[y]; };
		int ans=1;
		F(i,1,n)if(cmp(i,t))++ans;
		cout<<(ans<=k)<<'\n';
	}
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int zsy=1;cin>>testid;
	F(_,1,zsy)solve();
	// cerr<<"time used: "<<((double)clock()/CLOCKS_PER_SEC)<<endl;
	// cerr<<"memory used: "<<(abs(&ST-&ED)/1024.0/1024.0)<<"MiB"<<endl;
}
// g++ C-16.cpp -o a -std=gnu++14 -O2