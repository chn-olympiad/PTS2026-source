#include<bits/stdc++.h>
using namespace std;
int TEXT,n,m,yuan,ans;
int d[100005],x[100005],y[100005],dep[100005],f[100005][30];
vector <int> a[100005],g[100005];

void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	for(int i=1;i<=20;i++) f[u][i]=f[f[u][i-1]][i-1]; 
	for(auto v:a[u])
		if(v!=fa) dfs(v,u);
}
int lca(int a,int b){
	if(dep[a]>dep[b]) swap(a,b);
	for(int i=20;i>=0;i--)
		if(dep[a]+(1<<i)<=dep[b]){
			b=f[b][i];
		}
	if(a==b) return a;
	for(int i=20;i>=0;i--)
		if(f[a][i]!=f[b][i]) a=f[a][i],b=f[b][i];
	return f[a][0];
}
int query(int a,int b){
	int p=lca(a,b);
	if(a!=p&&b!=p) return dep[a]+dep[b]-2*dep[p]+1;
	else return max(dep[a],dep[b])-min(dep[a],dep[b])+1;
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>TEXT>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		d[u]++,d[v]++;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	cin>>m;
	dfs(1,0);
	for(int i=1;i<=n;i++)
		if(d[i]==n-1) yuan=i;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r,cntx=0,cnty=0;cin>>s>>t>>ox>>oy>>r;ans=0;
		if(yuan!=0){
			x[++cntx]=s;
			if(ox==1){
				if(s!=yuan) x[++cntx]=yuan;
				if(s!=t&&t!=yuan) x[++cntx]=t;
			}
			y[++cnty]=t;
			if(oy==1){
				if(t!=yuan) y[++cnty]=yuan;
				if(s!=t&&s!=yuan) y[++cnty]=s;
			}
			for(int i=1;i<=cntx;i++)
				for(int j=1;j<=cnty;j++){
					if(x[i]==yuan){
						if(y[j]==yuan&&r>=1) ++ans;
						if(y[j]!=yuan&&r>=2) ++ans;
					}
					else{
						if(x[i]==y[j]) ++ans;
						if(y[j]==yuan&&r>=2) ++ans;
						if(x[i]!=y[j]&&y[j]!=yuan&&r>=3) ++ans;
					}
				}
			cout<<ans<<'\n';
			continue;
		}
		if(r==1){
			if(ox==0&&oy==0&&s==t) ans=1;
			if(ox==0&&oy==1) ans=1;
			if(ox==1&&oy==0) ans=1;
			if(ox==1&&oy==1) ans=query(s,t);
			cout<<ans<<'\n';
			continue;
		}
		cout<<0<<'\n';
	}
}
