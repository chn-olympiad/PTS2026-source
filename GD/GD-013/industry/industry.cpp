#include <bits/stdc++.h>
using namespace std;
int cid,n,m,to[6005][6005],id[2005][2005],rnk[2005][2005],a[2005],tot,pa[100005];
vector<int> e[100005],vc[6005];
bitset<6005> srt;
void pre(int x,int fa);
int cmp(int x,int fx,int y,int fy){
	if(x==y&&fx==fy) return 0;
//	assert(fx||fy);
	int id1=id[x][fx],id2=id[y][fy];
//	cerr<<x<<' '<<fx<<' '<<y<<' '<<fy<<endl;
	if(to[id1][id2]!=to[0][0]) return to[id1][id2];
	if(to[id2][id1]!=to[0][0]) return (to[id1][id2]=-to[id2][id1]);
	if(!srt[id1]) pre(x,fx);
	if(!srt[id2]) pre(y,fy);
	int l1=vc[id1].size(),l2=vc[id2].size();
	for(int i=0;i<min(l1,l2);i++){
		int res=cmp(vc[id1][i],x,vc[id2][i],y);
		if(res==1) return (to[id1][id2]=1);
		if(res==-1) return (to[id1][id2]=-1);
	}
	to[id1][id2]=l1<l2?-1:l1==l2?0:1;
//	cerr<<x<<' '<<fx<<' '<<y<<' '<<fy<<' '<<to[id1][id2]<<'\n';
	return to[id1][id2];
}
void pre(int x,int fa){
//	cerr<<"begin"<<endl;
	int I=id[x][fa];
	srt[I]=1;
	for(int v:e[x])
		if(v^fa)
			vc[I].push_back(v);
//	if(!vc[I].size()) return ;
	stable_sort(vc[I].begin(),vc[I].end(),[&](int u,int v){
		return cmp(u,x,v,x)==1;	
	});
//	cerr<<"end"<<endl;
}
void dfs(int x,int fa){
	pa[x]=fa;
	for(int v:e[x])
		if(v^fa)
			dfs(v,x);
}
struct sub2{
	int pa[100005],dep[100005];
	void dfs(int x,int fa){
		dep[x]=dep[fa]+1,pa[x]=fa;
		for(int v:e[x])
			if(v^fa)
				dfs(v,x);
	}
	int lca(int u,int v){
		if(dep[u]<dep[v]) swap(u,v);
		while(dep[u]>dep[v]) u=pa[u];
		while(u^v) u=pa[u],v=pa[v]; 
		return u;
	}
	int dis(int u,int v){
		return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
	}
	void solve(){
		dfs(1,0);
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
//			cout<<lca(s,t)<<'\n';
			if(ox==oy&&ox) cout<<dis(s,t)<<'\n';
			else if(ox==oy) cout<<(s==t)<<'\n';
			else cout<<"1\n";
		}
	}
}s2;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>cid;
	cin>>n;
	for(int u,v,i=1;i<n;i++)
		cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
	cin>>m;
	if(cid==2) return s2.solve(),0;
	if(cid>=5&&cid<=8){
		memset(to,63,sizeof(to));
		for(int i=1;i<=n;i++){
			for(int j:e[i]) id[i][j]=++tot;
			id[i][0]=++tot;
		}
		for(int x=1;x<=n;x++){
			for(int i=1;i<=n;i++) a[i]=i;
			dfs(x,0);
//			cmp(1,0,3,2);
			stable_sort(a+1,a+n+1,[&](int u,int v){
				return cmp(u,pa[u],v,pa[v])==1;
			});
			rnk[x][a[1]]=1;
			for(int i=2;i<=n;i++){
				assert(cmp(a[i-1],pa[a[i-1]],a[i],pa[a[i]])!=-1);
				if(cmp(a[i-1],pa[a[i-1]],a[i],pa[a[i]])==0) rnk[x][a[i]]=rnk[x][a[i-1]];
				else rnk[x][a[i]]=i;
			}
		}
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
			cout<<(rnk[s][t]<=r?1:0)<<'\n';
		}
	}
	return 0;
}
/*
2 4
1 2
1 3
2 4
2
2 3 1 1 1
1 4 1 1 1
*/
