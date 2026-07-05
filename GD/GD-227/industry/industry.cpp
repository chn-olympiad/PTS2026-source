#include<bits/stdc++.h>
using namespace std;
#define psb push_back
const int N=2e5+10,M=6e3+10;
int C,n,m,x,y,z,r,tot,t,st[N],in[N],f[N],id[M][M],rk[N],kth[N],cnt[N];
vector<int>e[N],c[N],vc;
queue<int>q;
void dfs(int u,int fa){
	f[u]=fa;
	for(int v:e[u])
		if(v!=fa) dfs(v,u);
}
void dfs3(int u,int fa,vector<int>&vec);
int dfs2(int u,int fa){
	if(id[u][fa]) return id[u][fa];
	id[u][fa]=++tot;
	vector<int>vec;
	for(int v:e[u])
		if(v!=fa) dfs3(v,u,vec);
	for(int i:vec) c[id[u][fa]].psb(i),++in[i];
	return id[u][fa];
}
void dfs3(int u,int fa,vector<int>&vec){
	vec.psb(dfs2(u,fa));
	for(int v:e[u])
		if(v!=fa) dfs3(v,u,vec);
}
int chk(int x,int y){
	if(!y) return 1;
	for(int i=0;i<min(c[x].size(),c[y].size());++i){
		int u=c[x][i],v=c[y][i];
		if(rk[u]!=rk[v]) return (rk[u]>rk[v])-(rk[u]<rk[v]);
	}
	if(c[x].size()!=c[y].size()) return (c[x].size()>c[y].size())-(c[x].size()<c[y].size());
	return 0;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0),cout.tie(0);
	cin>>C>>n; cnt[0]=1,vc={0};
	for(int i=1;i<n;++i) cin>>x>>y,e[x].psb(y),e[y].psb(x);
	for(int i=1;i<=n;++i) dfs2(i,0);
	for(int i=1;i<=tot;++i)
		if(!in[i]) q.push(i);
	while(!q.empty()){
		int u=q.front(); q.pop();
		st[++t]=u;
		for(int v:c[u]){
			--in[v];
			if(!in[v]) q.push(v);
		}
	}
	for(int j=t,ct=0;j;--j){
		int i=st[j];
		sort(c[i].begin(),c[i].end(),[](int x,int y){return rk[x]>rk[y];});
		int l=0,r=ct;
		while(l<r){
			int mid=(l+r+1)>>1;
			if(chk(i,kth[mid])>=0) l=mid;
			else r=mid-1;
		}
		rk[i]=l;
		if(chk(i,kth[l])){
			for(int k=1;k<=tot;++k) rk[k]+=(rk[k]>l);
			++rk[i],++ct;
		}
		for(int i=1;i<=tot;++i) kth[rk[i]]=i;
	}
	cin>>m;
	while(m--){
		cin>>x>>y>>z>>z>>r; dfs(x,0);
		int cnt=1;
		for(int i=1;i<=n;++i) cnt+=(rk[id[i][f[i]]]>rk[id[y][f[y]]]);
		cout<<(cnt<=r)<<'\n';
	}
	return 0;
}
