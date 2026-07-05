#include<bits/stdc++.h>
#define N 100005
#define S 20
#define mN 2005
using namespace std;
int CASE;
int n,m,d[N],p[S][N],f[mN][mN],dp[N],id[N],a[N];
vector<int> to[N],val[N];
void add(int u,int v){to[u].push_back(v);}
void dfs(int u,int fa){
	p[0][u]=fa,d[u]=d[fa]+1;
	for(int i=1;i<S;i++)p[i][u]=p[i-1][p[i-1][u]];
	for(int v:to[u])if(v^fa){
		dfs(v,u);
	}
}
int LCA(int u,int v){
	if(d[u]<d[v])swap(u,v);
	for(int i=S-1;i>=0;i--)
		if(d[p[i][u]]>=d[v])u=p[i][u];
	if(u==v)return u;
	for(int i=S-1;i>=0;i--)
		if(p[i][u]!=p[i][v])u=p[i][u],v=p[i][v];
	return p[0][u];
}
void dfs2(int u,int fa){
	dp[u]=1;
	for(int v:to[u])if(v^fa){
		dfs2(v,u),val[u].push_back(v);
		dp[u]=max(dp[u],dp[v]+1);
	}
}
bool cmp(const int &x,const int &y){return dp[x]<dp[y];}
bool cmp2(const int &x,const int &y){return val[x]<val[y];}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v),add(v,u);
	}
	cin>>m;
	if(CASE==1){
		int x=0;
		for(int i=1;i<=n;i++){
			if((int)to[i].size()==n-1)x=i;
		}
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t)cout<<1<<'\n';
				else if(s==x)cout<<(r>1)<<'\n';
				else if(t==x)cout<<(r>1)<<'\n';
				else cout<<(r>=3)<<'\n';
			}
			if(ox==1&&oy==0){
				if(s==t)cout<<1<<'\n';
				else if(s==x)cout<<1+(r>1)<<'\n';
				else if(t==x)cout<<1+(r>1)<<'\n';
				else cout<<1+(r>1)+(r>=3)<<'\n';
			}
			if(ox==0&&oy==1){
				if(s==t)cout<<1<<'\n';
				else if(s==x)cout<<1+(r>1)<<'\n';
				else if(t==x)cout<<1+(r>1)<<'\n';
				else cout<<1+(r>1)+(r>=3)<<'\n';
			}
			if(ox==1&&oy==1){
				if(s==t)cout<<1<<'\n';
				else if(s==x)cout<<2+2*(r>1)<<'\n';
				else if(t==x)cout<<2+2*(r>1)<<'\n';
				else cout<<3+4*(r>1)+2*(r>=3)<<'\n';
			}
		}
		return;
	}
	if(CASE==2){
		dfs(1,0);
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				cout<<(s==t)<<'\n';
			}
			if(ox==1&&oy==0){
				cout<<(1)<<'\n';
			}
			if(ox==0&&oy==1){
				cout<<(1)<<'\n';
			}
			if(ox==1&&oy==1){
				cout<<d[s]+d[t]-2*d[LCA(s,t)]+1<<'\n';
			}
		}
	}
	if(5<=CASE&&CASE<=8){
		for(int i=1;i<=n;i++)id[i]=i;
		for(int rt=1;rt<=n;rt++){
			dfs2(rt,0);
			stable_sort(id+1,id+1+n,cmp);
			for(int dd=1,l=1,r=0;dd<=dp[rt];l=r+1,dd++){
				while(dp[id[r+1]]==dd)++r;
				for(int i=l;i<=r;i++)if(val[id[i]].size()){
					for(int &j:val[id[i]]){
						j=n-a[j]+1;
					}
					stable_sort(val[id[i]].begin(),val[id[i]].end(),greater<int>());
				}
				stable_sort(id+l,id+r+1,cmp2);
				for(int i=r;i>=l;i--){
					if(i==r||cmp2(id[i],id[i+1]))a[id[i]]=i;
					else a[id[i]]=a[id[i+1]];
				}
				for(int i=l;i<=r;i++)if(val[id[i]].size()){
					val[id[i]].clear();
				}
			}
			// cerr<<rt<<endl;
			// for(int i=1;i<=n;i++)cerr<<n-a[i]+1<<' ';
			// cerr<<endl;
			for(int i=1;i<=n;i++){
				f[rt][i]=n-a[i]+1;
				a[i]=0;
			}
		}
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			assert(ox==0&&oy==0);
			cout<<(f[s][t]<=r)<<'\n';
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T=1;
	cin>>CASE;
	while(T--)solve();
	return 0;
}