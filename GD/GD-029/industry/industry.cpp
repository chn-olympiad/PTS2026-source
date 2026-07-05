#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const int N=1e5+5,M=2005,base=1145141;
vector<ull> hsh[N];
vector<int> ve[N],G[N];
int cid,n,q,sz[N],ord[N],ans[M][M],fa[N][25],d[N];
bool cmp(int a,int b) {
	int l=0,r=min(ve[a].size(),ve[b].size())-1,pos=-1;
	while(l<=r) {
		int mid=l+r>>1;
		if(hsh[a][mid]!=hsh[b][mid]) pos=mid,r=mid-1;
		else l=mid+1;
	}
	if(!~pos) return ve[a].size()>ve[b].size();
	return ve[a][pos]>ve[b][pos];
}
void dfs(int u,int pre)  {
	int flag=false;
	for(int v:G[u]) {
		if(v==pre) continue;
		dfs(v,u);
		flag=true;
	}
	if(!flag) {
		sz[u]=1,ve[u].push_back(1),hsh[u].push_back(1);
		return;
	}
    int cnt=0;
    for(int v:G[u]) if(v!=pre) ord[++cnt]=v;
	sort(ord+1,ord+cnt+1,cmp);
	sz[u]=1;
	for(int i=1; i<=cnt; i++) {
		for(int j:ve[ord[i]]) ve[u].push_back(j+sz[u]);
		sz[u]+=sz[ord[i]];
	}
	hsh[u].resize(ve[u].size());
	hsh[u][0]=ve[u][0];
	for(int i=1; i<ve[u].size(); i++) hsh[u][i]=hsh[u][i-1]*base+ve[u][i];
}
void prep(int u,int pre,int dep) {
	fa[u][0]=pre,d[u]=dep;
	for(int i=1; i<=20; i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:G[u]) {
		if(v==pre) continue;
		prep(v,u,dep+1);
	} 
}
int lca(int u,int v) {
	if(d[u]<d[v]) swap(u,v);
	for(int i=20; i>=0; i--) if(d[fa[u][i]]>=d[v]) u=fa[u][i];
	if(u==v) return u;
	for(int i=20; i>=0; i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	cin>>cid>>n;
	for(int i=1; i<n; i++) {
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(cid==1) {
		int rt;
		for(int i=1; i<=n; i++) if(G[i].size()==n-1) rt=i;
		cin>>q;
		while(q--) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> vea,veb;
			if(ox) {
				if(s!=rt&&t!=rt) vea.push_back(s),vea.push_back(rt),vea.push_back(t);
				else if(s==rt&&t==rt) vea.push_back(rt);
				else vea.push_back(s),vea.push_back(t);
			} else vea.push_back(s);
			if(oy) {
				if(s!=rt&&t!=rt) veb.push_back(s),veb.push_back(rt),veb.push_back(t);
				else if(s==rt&&t==rt) veb.push_back(rt);
				else veb.push_back(s),veb.push_back(t);
			} else veb.push_back(t);
			int ans=0;
			for(int i:vea) for(int j:veb) {
				int val;
				if(i==j) val=1;
				else {
					if(i!=rt) {
						if(j==rt) val=2;
						else val=3;
					} else val=2;
				}
				ans+=(val<=r);
			}
			cout<<ans<<"\n";
		}
	} else if(cid==2) {
		prep(1,0,1);
		cin>>q;
		while(q--) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy) cout<<d[s]+d[t]-2*d[lca(s,t)]+1<<"\n";
			else if(!ox&&!oy) cout<<(s==t)<<"\n";
			else cout<<1<<"\n";
		}
		return 0;
	} else {
		for(int rt=1; rt<=n; rt++) {
			for(int i=1; i<=n; i++) ve[i].clear(),hsh[i].clear();
			dfs(rt,0);
			for(int i=1; i<=n; i++) ord[i]=i;
			sort(ord+1,ord+n+1,cmp);
			for(int i=1; i<=n; i++) {
				if(ve[ord[i]].size()==ve[ord[i-1]].size()&&hsh[ord[i]].back()==hsh[ord[i-1]].back()) ans[rt][ord[i]]=ans[rt][ord[i-1]];
				else ans[rt][ord[i]]=i;
			}
		}
		cin>>q;
		while(q--) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<(ans[s][t]<=r)<<"\n";
		}
	}
	return 0;
}
