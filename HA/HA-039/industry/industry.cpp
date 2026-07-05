#include <bits/stdc++.h>
#define ll unsigned long long
using namespace std;
const int N=1000010;
int c,n,m,d[N],hd[N],ver[2*N],idx,nxt[2*N],hs[N],s[N],f[N],dfn[N],top[N],dep[N],rk[N],ans[N];
struct node{
	int t,r,i;
};
set <int> v,w;
vector <node> vt[N];
vector <int> e[N],q[N],res;
void add(int u,int v){
	ver[++idx]=v;
	nxt[idx]=hd[u];
	hd[u]=idx;
}
void dfs1(int p,int fa){
	hs[p]=0,s[p]=1,d[p]=d[fa]+1,f[p]=fa;
	for(int i=hd[p];i;i=nxt[i]){
		int v=ver[i];
		if(v==fa) continue;
		dfs1(v,p);
		s[p]+=s[v];
		if(s[hs[p]]<s[v]) hs[p]=v;
	}
}
void dfs2(int p,int t){
	top[p]=t,dfn[p]=++idx;
	if(hs[p]) dfs2(hs[p],t);
	for(int i=hd[p];i;i=nxt[i]) if(ver[i]!=f[p]&&ver[i]!=hs[p]) dfs2(ver[i],ver[i]);
}
int lca(int u,int v){
	while(top[u]!=top[v]){
		if(d[top[u]]<d[top[v]]) swap(u,v);
		u=f[top[u]];
	}
	return (d[u]<d[v]?u:v);
}
int dis(int x,int y){
	return d[x]+d[y]-2*d[lca(x,y)]+1;
}
void dfs(int p,int fa){
	hs[p]=0;
	for(int i=hd[p];i;i=nxt[i]){
		int v=ver[i];
		if(v==fa) continue;
		dfs(v,p);
		e[p].push_back(v);
		if(dep[hs[p]]<dep[v]) hs[p]=v;
	}
	dep[p]=dep[hs[p]]+1;
	q[dep[p]].push_back(p);
}
int judge(int x,int y){
	for(int i=0;i<min(e[x].size(),e[y].size());i++){
		if(rk[e[x][i]]<rk[e[y][i]]) return 1;
		else if(rk[e[x][i]]>rk[e[y][i]]) return 0;
	}
	if(e[x].size()==e[y].size()) return 2;
	else if(e[x].size()<e[y].size()) return 1;
	else return 0;
}
bool cmp(int x,int y){
	return judge(x,y)>=1;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		d[u]++,d[v]++;
		add(u,v),add(v,u);
	}
	if(c==1){
		int p=0;
		for(int i=1;i<=n;i++) if(d[i]==n-1) p=i;
		cin>>m;
		while(m--){
			int s,t,x,y,r,ans=0;
			cin>>s>>t>>x>>y>>r;
			v.clear(),w.clear();
			v.insert(s),w.insert(t);
			if(x) v.insert(p),v.insert(t);
			if(y) w.insert(p),w.insert(s);
			for(int a:v) for(int b:w){
				int v=0;
				if(a==p) v=(b==p?1:2);
				else v=(b==a?1:(b==p?2:3));
				ans+=(v<=r); 
			} 
			cout<<ans<<"\n";
		} 
	}
	else if(c==2){
		for(int i=1;i<=n;i++) d[i]=0;
		dfs1(1,0),idx=0,dfs2(1,1);
		cin>>m;
		while(m--){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			if(x&y) cout<<dis(s,t)<<"\n";
			else if(x|y) cout<<"1\n";
			else cout<<(s==t)<<"\n";
		} 
	}
	else if(c<=8){
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			vt[s].push_back({t,r,i});
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) e[j].clear(),q[j].clear(),rk[j]=0;
			dfs(i,0);
			for(int j=1;j<=dep[i];j++){
				for(int x:q[j])	sort(e[x].begin(),e[x].end(),cmp);
				sort(q[j].begin(),q[j].end(),cmp);
				rk[q[j][0]]=1;
				for(int k=1;k<q[j].size();k++) rk[q[j][k]]=(judge(q[j][k-1],q[j][k])==2?rk[q[j][k-1]]:k+1);
			}
			res.clear();
			for(int j=dep[i];j>=1;j--) for(int x:q[j]) res.push_back(x);
			rk[1]=1;
			for(int j=1;j<res.size();j++) rk[res[j]]=(judge(res[j-1],res[j])==2?rk[res[j-1]]:j+1);
			for(node k:vt[i]) ans[k.i]=(rk[k.t]<=k.r);
		}
		for(int i=1;i<=m;i++) cout<<ans[i]<<"\n";
	}
	return 0;
}

