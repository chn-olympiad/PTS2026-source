#include<bits/stdc++.h>
using namespace std;
#define int long long
#define Lint __int128
const int N=3e5+10;
int kkksc03;
int n;
vector<int>e[N];
int dep[N]={-1},fa[N][20];
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;i--)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	if(x==y)return x;
	for(int i=19;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
int dist(int x,int y){return dep[x]+dep[y]-dep[lca(x,y)]*2;}
void dfs(int x,int _fa){
	fa[x][0]=_fa;
	for(int i=1;i<=19;i++)fa[x][i]=fa[fa[x][i-1]][i-1];
	dep[x]=dep[_fa]+1;
	for(int y:e[x]){
		if(y==_fa)continue;
		dfs(y,x);
	}
}
Lint bad_hs[N];
int len_hs[N];
void dfs_slow(int x,int fa){
	vector<pair<Lint,int> >a;dep[x]=dep[fa]+1;
	for(int y:e[x]){
		if(y==fa)continue;
		dfs_slow(y,x);
		a.push_back({bad_hs[x],len_hs[y]});
	}
	sort(a.begin(),a.end());
	len_hs[x]=0;
	for(int i=(int)a.size()-1;i>=0;i--){
		Lint c=1;for(int j=1;j<=a[i].second;j++)c*=n;
		bad_hs[x]=bad_hs[x]*c+a[i].first;
		len_hs[x]+=a[i].second;
	}
	len_hs[x]++;
	Lint c=0;
	for(int i=1;i<len_hs[x];i++)c=c*n+1;
	bad_hs[x]=bad_hs[x]*n+c*n;
}
struct hshnode{
	vector<int>a;
	void insert(int x){a.push_back(x);}
	void operator+=(hshnode b){for(int x:b.a)a.push_back(x);}
	bool operator>(const hshnode &b){
		for(int i=0;i<min(a.size(),b.a.size());i++){
			if(a[i]>b.a[i])return 1;
			if(a[i]<b.a[i])return 0;
		}
		return a.size()>b.a.size();
	}
	bool operator<(const hshnode &b){
		for(int i=0;i<min(a.size(),b.a.size());i++){
			if(a[i]<b.a[i])return 1;
			if(a[i]>b.a[i])return 0;
		}
		return a.size()<b.a.size();
	}
	void modi(int k){
		for(int i=0;i<a.size();i++)a[i]+=k;
	}
	void clear(){a.clear();}
}hs[N];
void dfs2(int x,int fa){
	vector<hshnode>a;
	for(int y:e[x]){
		if(y==fa)continue;
		dfs2(y,x);
		a.push_back(hs[y]);
	}
	sort(a.begin(),a.end());
	hs[x].clear();
	for(int i=(int)a.size()-1;i>=0;i--){
		hs[x]+=a[i];
	}
	hs[x].modi(1);hs[x].insert(0);
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>kkksc03>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);e[v].push_back(u);
	}
	dfs(1,0);
	if(kkksc03==1){
		int root=0;
		for(int i=1;i<n;i++)if(e[i].size()==n-1)root=i;
		int q;cin>>q;
		while(q--){
			int s,t,ox,oy,k;//比自己大的个数<k
			cin>>s>>t>>ox>>oy>>k;
			int sx,tx,sy,ty;
			if(ox==0)sx=tx=s;else sx=s,tx=t;
			if(oy==0)sy=ty=t;else sy=s,ty=t;
			int x0=0,x1=0,y0=0,y1=0;
			if(sx!=tx||(sx==tx&&sx==root))x0=1;
			if(sx==tx&&sx!=root)x1=1;else{x1=2;if(sx==root)x1--;if(tx==root)x1--;}
			if(sy!=ty||(sy==ty&&sy==root))y0=1;
			if(sy==ty&&sy!=root)y1=1;else{y1=2;if(sy==root)y1--;if(ty==root)y1--;}
			int ans=0;
			if(k>=1){
				ans+=min(x0,y0);
				if(ox||oy||s==t)ans+=min(x1,y1);
			}
			if(k>=2){
				ans+=x0*y1+x1*y0;
			}
			if(k>=3){
				if(!ox){
					if(s!=root){
						if(!oy)ans+=(t!=root&&t!=s);
						else ans+=x1*max(0ll,y1-1);
					}
				}
				else{
					if(!oy)ans+=max(0ll,x1-1);
					else ans+=x1*max(0ll,y1-1);
				}
			}
			cout<<ans<<"\n";
//			if(q==19){
//				cout<<root<<"\n";
//				cout<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<k<<"\n";
//				cout<<x0<<" "<<x1<<" "<<y0<<" "<<y1<<"\n";
//			}
		}
		return 0;
	}
	if(kkksc03==2){
		int q;cin>>q;
		while(q--){
			int s,t,ox,oy,k;//比自己大的个数<k
			cin>>s>>t>>ox>>oy>>k;
			if(!ox||!oy){
				if(ox||oy||s==t)cout<<1<<"\n";
				else cout<<0<<"\n";
			}
			else{
				cout<<dist(s,t)+1<<"\n";
			}
		}
		return 0;
	}
	int q;cin>>q;
	while(q--){
		int s,t,ox,oy,k;//比自己大的个数<k
		cin>>s>>t>>ox>>oy>>k;
		dfs2(s,0);
		int ans=1;
		for(int i=1;i<=n&&ans<=k;i++)if(hs[i]>hs[t])ans++;
		if(ans<=k)ans=1;
		else ans=0;
		cout<<ans<<"\n"; 
	}
	return 0;
}
/*
1 5
1 2
1 3
1 4
1 5
1
1 3 0 0 1
*/
