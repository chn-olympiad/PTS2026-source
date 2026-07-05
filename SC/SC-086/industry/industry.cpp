#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
#define pii pair<int,int>
using namespace std;
const int N=1e5+15;

int n,m;
vector<int> e[N];

namespace SU_1{
	int rt;
	
	void find_rt(){
		if(e[1].size()==n-1) rt=1;
		else rt=e[1][0];
	}
	
	int val(int s,int t,int r){
		if(s==t) return 1;
		else if(s==rt) return (r>=2);
		else{
			if(t==rt) return (r>=2);
			else return (r>=3);
		}
	}
}

vector<int> f[N],H,G[N];
bool fl[N];
vector<pii> q[N];
int R[N],fah[N],D[N];
int ans[N];

bool operator ==(vector<int> a,vector<int> b){
	int p=a.size(),q=b.size();
	if(p!=q) return 0;
	if(q==0) return 1;
	p--,q--;
	rep(i,0,p) if(!(a[i]==b[i]||f[a[i]]==f[b[i]])) return 0;
	return 1;
}

bool operator >(vector<int> a,vector<int> b){
	int p=a.size(),q=b.size();
	int o=min(p,q);
	if(!o) return p;
	o--;
	rep(i,0,o){
		if(f[a[i]]>f[b[i]]) return 1;
		if(!(f[a[i]]==f[b[i]])) return 0;
	}
	return p>q;
}

void dfs(int u,int fa){
	fah[u]=fa,D[u]=D[fa]+1;
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
	sort(f[u].begin(),f[u].end(),[](int x,int y){return f[x]>f[y];});
	while(fa) f[fa].push_back(u),fa=fah[fa];
}

int wei(int y){
	int res=1;
	rep(i,1,n) res+=(f[i]>f[y]);
	return res;
}

void dfs_(int u,int fa){
	cout<<u<<"{";
	rep(i,1,n){
		cout<<i<<':';
		for(auto v:f[i]) cout<<v;
		cout<<' ';
	}
	cout<<'\n';
	for(auto p:q[u]){
		int v=p.first,i=p.second;
		if(!fl[v]) fl[v]=1,H.push_back(v);
		G[v].push_back(i);
	}
	for(auto v:H){
		int w=wei(v);
		for(auto k:G[v]) ans[k]+=(w<=R[k]);
		G[v].clear(),fl[v]=0;
	}
	vector<int> tr[2];
	for(auto v:e[u]){
		if(v==fa) continue;
		tr[0]=f[u],tr[1]=f[v];
		for(int i=(int)f[u].size()-1,j=(int)f[v].size()-1;i>=0&&j>=0;--i) if(f[u][i]==f[v][j]) f[u].erase(f[u].begin()+i),j--;
		for(int i=0;;++i) if(f[u][i]==v){f[u].erase(f[u].begin()+i);break;}
		vector<int> res;
		int x=0,y=0;
		for(;x<f[u].size()&&y<f[v].size();){
			if(f[u][x]>f[v][y]) res.push_back(f[u][x]),x++;
			else res.push_back(f[v][y]),y++;
		}
		while(x<f[u].size()) res.push_back(f[u][x]),x++;
		while(y<f[v].size()) res.push_back(f[v][y]),y++;
		f[v]=res;bool tg=0;
		for(int i=0;i<f[v].size();++i) if(u>f[v][y]){f[v].insert(f[v].begin(),u),tg=1;break;}
		if(!tg) f[v].push_back(u);
		dfs_(v,u);
		f[u]=tr[0],f[v]=tr[1];
	}
}


signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	cin>>n;
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==1){
		SU_1::find_rt();
		using SU_1::rt;
		using SU_1::val;
		cin>>m;
		while(m--){
			int s,t,X,Y,r;
			cin>>s>>t>>X>>Y>>r;
			if(X==0&&Y==0) cout<<val(s,t,r)<<'\n';
			else if(X==0){
				if(s==t) cout<<val(s,t,r)<<'\n';
				else if(s==rt||t==rt) cout<<val(s,t,r)+val(s,s,r)<<'\n';
				else cout<<val(s,t,r)+val(s,rt,r)+val(s,s,r)<<'\n';
			}else if(Y==0){
				if(s==t) cout<<val(s,t,r)<<'\n';
				else if(s==rt||t==rt) cout<<val(s,t,r)+val(t,t,r)<<'\n';
				else cout<<val(s,t,r)+val(rt,t,r)+val(t,t,r)<<'\n';
			}else{
				if(s==t) cout<<val(s,t,r)<<'\n';
				else if(s==rt||t==rt) cout<<val(s,t,r)+val(s,s,r)+val(t,t,r)+val(t,s,r)<<'\n';
				else cout<<val(s,t,r)+val(s,rt,r)+val(s,s,r)+val(rt,t,r)+val(rt,rt,r)+val(rt,s,r)+val(t,t,r)+val(t,rt,r)+val(t,s,r)<<'\n';
			}
		}
		return 0;
	}
	dfs(1,0);
	cin>>m;vector<int> h;
	rep(i,1,m){
		int s,t,X,Y;h.clear();
		cin>>s>>t>>X>>Y>>R[i];
		if(X==0&&Y==0) q[s].push_back({t,i});
		else{
			int u=s,v=t;
			while(u!=v){
				if(D[u]<D[v]) swap(u,v);
				h.push_back(u),u=fah[u];
			}
			h.push_back(u);
//			for(auto v:h) cout<<v<<' ';cout<<'\n';
			if(X==0) for(auto v:h) q[s].push_back({v,i});
			else if(Y==0) for(auto v:h) q[v].push_back({t,i});
			else for(auto u:h) for(auto v:h) q[u].push_back({v,i});
		}
	}
	dfs_(1,0);
	rep(i,1,m) cout<<ans[i]<<'\n';
	return 0;
}