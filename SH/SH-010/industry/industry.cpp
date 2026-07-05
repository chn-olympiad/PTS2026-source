#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

bool Mst;

constexpr int N = 1e5+5, M = N<<6;

mt19937_64 rng(1099);
ull sg[N<<1];

int tc,n,m;
vector<pair<int,int>> G[N];
pair<int,int> e[N<<1];

int res[N<<1];
int rt[N],ls[M],rs[M],stot;
ull val[M];
int cnt[M];
void ins(int &u,int L,int R,int x){
	if(!u)u=++stot;
	val[u]+=sg[x],++cnt[u];
	if(L==R)return;
	int M=L+R>>1;
	if(x<=M)ins(ls[u],L,M,x);
	else ins(rs[u],M+1,R,x);
}
int cmp(int u,int v,int L,int R,int delu,int delv){
	ull hl=val[u],hr=val[v];
	if(L<=delu&&delu<=R)hl-=sg[delu];
	if(L<=delv&&delv<=R)hr-=sg[delv];
	if(hl==hr)return 0;
	if(L==R){
		int cl=cnt[u]-(delu==L);
		int cr=cnt[v]-(delv==L);
		if(cl>cr)return 1;
		return -1;
	}
	int M=L+R>>1;
	int t=cmp(rs[u],rs[v],M+1,R,delu,delv);
	return t?:cmp(ls[u],ls[v],L,M,delu,delv);
}

int deg[N];
int cmp(int a,int b){
	int delu=0,delv=0;
	if(deg[e[a].sec]==0)delu=res[a^1];
	if(deg[e[b].sec]==0)delv=res[b^1];
	return cmp(rt[e[a].sec],rt[e[b].sec],1,2*n,delu,delv);
}

struct Cmp{
	bool operator()(int a,int b)const{
		return cmp(a,b)==1;
	}
};
priority_queue<int,vector<int>,Cmp> q;
bool inq[N<<1];
int tot;
void ins(int id){
	auto [u,v]=e[id];
	--deg[u];
	ins(rt[u],1,2*n,res[id]);
	// si[id]=ss[id];
	// ++si[id][res[id]];
	// rep(i,1,2*n)sv[u][i]+=si[id][i];
	if(deg[u]==1){
		for(auto [w,i]:G[u])if(!res[i]){
			inq[i^1]=1;
			q.push(i^1);
		}
	}
	if(deg[u]==0){
		for(auto [w,i]:G[u])if(!inq[i^1]){
			inq[i^1]=1;
			q.push(i^1);
		}
	}
}

int c[N<<1];
void add(int x,int y){while(x<=2*n)c[x]+=y,x+=x&-x;}
int sum(int x){ll ret=0;while(x)ret+=c[x],x-=x&-x;return ret;}
vector<tuple<int,int,int>> Q[N],Qc[N];
int tmp[N];
int ans[N];
int tf[N],d[N];
int to[20][N];
void dfs0(int u,int fa){
	tf[u]=fa,d[u]=d[fa]+1;
	to[0][u]=fa;
	for(auto [v,i]:G[u])if(v!=fa){
		add(res[i],1),tmp[v]=i;
		dfs0(v,u);
	}
}
vector<int> getp(int u,int v){
	vector<int> res;
	if(d[u]<d[v])swap(u,v);
	while(d[u]>d[v])res.push_back(u),u=tf[u];
	while(u!=v)res.push_back(u),res.push_back(v),u=tf[u],v=tf[v];
	res.push_back(u);
	return res;
}
int lca(int u,int v){
	if(d[u]<d[v])swap(u,v);
	per(i,19,0)if(d[to[i][u]]>=d[v])u=to[i][u];
	if(u==v)return u;
	per(i,19,0)if(to[i][u]!=to[i][v])
		u=to[i][u],v=to[i][v];
	return tf[u];
}
int la(int x,int y){
	per(i,19,0)if(y>>i&1)x=to[i][x];
	return x;
}
int kop(int x,int y,int l,int k){
	int all=d[x]+d[y]-2*d[l];
	if(d[x]-d[l]>=k)return la(x,k);
	return la(y,all-k);
}
void dfs1(int u,int fa){
	tmp[u]=0;add(2*n,1);
	for(auto [v,r,id]:Q[u]){
		ans[id]+=n-sum(res[tmp[v]])<r;
	}
	for(auto [v,r,id]:Qc[u]){
		int l=lca(u,v);
		int dd=d[u]+d[v]-2*d[l];
		int L=0,R=dd;while(L<R){
			int mid=L+R+1>>1;
			int p=kop(u,v,l,mid);
			if(n-sum(res[tmp[p]])<r)L=mid;
			else R=mid-1;
		}
		ans[id]+=L+1;
	}
	add(2*n,-1);
	for(auto [v,i]:G[u])if(v!=fa){
		tmp[u]=i^1;
		add(res[i],-1),add(res[i^1],1);
		dfs1(v,u);
		add(res[i],1),add(res[i^1],-1);
		tmp[v]=i;
	}
}

bool Med;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	cin>>tc>>n;
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		G[u].emplace_back(v,i*2);
		G[v].emplace_back(u,i*2+1);
		e[i*2]={u,v},e[i*2+1]={v,u};
		++deg[u],++deg[v];
	}
	rep(i,1,2*n)sg[i]=rng();
	rep(i,1,n)if(deg[i]==1){
		for(auto [v,id]:G[i])q.push(id^1),inq[id^1]=1;
	}
	while(!q.empty()){
		int u=q.top();q.pop();
		vector<int> vt={u};
		while(!q.empty()&&cmp(q.top(),u)==0)vt.push_back(q.top()),q.pop();
		++tot;for(auto i:vt)res[i]=tot,ins(i);
	}
	res[0]=2*n;
	dfs0(1,0);
	rep(j,1,19)rep(i,1,n)to[j][i]=to[j-1][to[j-1][i]];
	cin>>m;rep(i,1,m){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(ox==0&&oy==0){
				ans[i]=s==t;
				continue;
			}
			if(ox==1&&oy==1){
				int l=lca(s,t);
				ans[i]=d[s]+d[t]-2*d[l]+1;
				continue;
			}
			ans[i]=1;
			continue;
		}
		if(ox==0&&oy==1){
			Qc[s].emplace_back(t,r,i);
			continue;
		}
		if(ox==1||oy==1){
			vector<int> v1,v2;
			if(ox==1)v1=getp(s,t);
			else v1={s};
			if(oy==1)v2=getp(s,t);
			else v2={t};
			for(auto x:v1)for(auto y:v2)Q[x].emplace_back(y,r,i);
			continue;
		}
		assert(ox==0&&oy==0);
		// tmp[s]=2*n,dfs0(s,0);
		// int cnt=0;rep(i,1,n)cnt+=tmp[i]>tmp[t];
		// cout<<(cnt<r)<<'\n';
		Q[s].emplace_back(t,r,i);
	}
	dfs1(1,0);rep(i,1,m)cout<<ans[i]<<'\n';
}