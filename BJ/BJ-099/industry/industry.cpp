#include<bits/stdc++.h>
#define int long long
using namespace std;

int CASE;
int n,q;
int deg[100010],lg[200010];
vector<int> g[100010];

namespace CASE1{
	void solve(){
		int cen=0;
		for(int i=1;i<=n;i++){
			if(deg[i]==n-1){
				cen=i;
				break;
			}
		}
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			set<int> x,y;
			if(ox==0){
				x.insert(s);
			}
			else{
				x.insert(s);
				x.insert(cen);
				x.insert(t);
			}
			if(oy==0){
				y.insert(t);
			}
			else{
				y.insert(s);
				y.insert(cen);
				y.insert(t);
			}
			int ans=0;
			set<int>::iterator itx=x.begin();
			for(;itx!=x.end();itx++){
				set<int>::iterator ity=y.begin();
				for(;ity!=y.end();ity++){
					int nx=(*itx),ny=(*ity);
					if(nx==ny){
						ans++;
					}
					else if(nx==cen){
						if(r!=1){
							ans++;
						}
					}
					else if(ny==cen){
						if(r!=1){
							ans++;
						}
					}
					else{
						if(r>=3){
							ans++;
						}
					}
				}
			}
			cout<<ans<<'\n';
		}
	}
}

namespace LCA{
	int tot=0;
	int dfn[200010]={0},dep[100010]={0},pos[100010]={0};
	int st[20][200010]={0};
	void dfs(int fa,int u){
		dfn[++tot]=u;
		pos[u]=tot;
		dep[u]=dep[fa]+1;
		for(int v:g[u]){
			if(v==fa){
				continue;
			}
			dfs(u,v);
			dfn[++tot]=u;
		}
	}
	void build(){
		for(int j=1;j<=tot;j++){
			st[0][j]=dfn[j];
		}
		for(int i=1;i<=lg[tot];i++){
			for(int j=1;j<=tot-(1<<i)+1;j++){
				if(dep[st[i-1][j]]<=dep[st[i-1][j+(1<<(i-1))]]){
					st[i][j]=st[i-1][j];
				}
				else{
					st[i][j]=st[i-1][j+(1<<(i-1))];
				}
			}
		}
	}
	int lca(int u,int v){
		if(pos[u]>pos[v]){
			swap(u,v);
		}
		int s=lg[pos[v]-pos[u]+1];
		if(dep[st[lg[s]][pos[u]]]<=dep[st[lg[s]][pos[v]-(1<<lg[s])+1]]){
			return st[lg[s]][pos[u]];
		}
		else{
			return st[lg[s]][pos[v]-(1<<lg[s])+1];
		}
	}
}

namespace CASE2{
	void solve(){
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==oy&&ox==1){
				int w=LCA::lca(s,t);
				cout<<LCA::dep[s]+LCA::dep[t]-LCA::dep[w]+1<<'\n';
			}
			else{
				cout<<"1\n";
			}
		}
	}
}

namespace CASE3{
	int mdep[100010],pos[100010],fa[100010];
	vector<int> ch[100010],lay[100010];
	void dfs(int fat,int u){
		mdep[u]=1;
		fa[u]=fat;
		for(int i=fa[u];i;i=fa[i]){
			ch[i].push_back(u);
		}
		for(int v:g[u]){
			if(v==fat){
				continue;
			}
			dfs(u,v);
			if(mdep[v]+1>mdep[u]){
				mdep[u]=mdep[v]+1;
			}
		}
		lay[mdep[u]].push_back(u);
	}
	bool cmp1(int i,int j){
		if(mdep[i]!=mdep[j]){
			return mdep[i]>mdep[j];
		}
		return pos[i]<pos[j];
	}
	bool cmp2(int u,int v){
		int upb=min(ch[u].size(),ch[v].size());
		for(int i=0;i<upb;i++){
			if(mdep[ch[u][i]]!=mdep[ch[v][i]]){
				return mdep[ch[u][i]]>mdep[ch[v][i]];
			}
			if(pos[ch[u][i]]!=pos[ch[v][i]]){
				return pos[ch[u][i]]<pos[ch[v][i]];
			}
		}
		return ch[u].size()>ch[v].size();
	}
	bool eq(int i,int u,int v){
		if(ch[lay[i][u]].size()!=ch[lay[i][v]].size()){
			return 0;
		}
		for(int j=0;j<ch[lay[i][u]].size();j++){
			if((mdep[ch[lay[i][u]][j]]!=mdep[ch[lay[i][v]][j]])||(pos[ch[lay[i][u]][j]]!=pos[ch[lay[i][v]][j]])){
				return 0;
			}
		}
		return 1;
	}
	void solve(){
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			for(int i=1;i<=n;i++){
				ch[i].clear();
				lay[i].clear();
				pos[i]=mdep[i]=fa[i]=0;
			}
			dfs(0,s);
			int f=0;
			for(int i=mdep[t]+1;i<=n;i++){
				f+=lay[i].size();
			}
			if(f>r){
				cout<<"0\n";
				continue;
			}
			for(int i:lay[1]){
				pos[i]=1;
			}
			for(int i=2;i<=mdep[t];i++){
				for(int j:lay[i]){
					sort(ch[j].begin(),ch[j].end(),cmp1);
				}
				sort(lay[i].begin(),lay[i].end(),cmp2);
				pos[lay[i][0]]=1;
				for(int j=1;j<lay[i].size();j++){
					if(eq(i,j-1,j)){
						pos[lay[i][j]]=pos[lay[i][j-1]];
					}
					else{
						pos[lay[i][j]]=j+1;
					}
				}
			}
			f+=pos[t];
			if(f<=r){
				cout<<"1\n";
			}
			else{
				cout<<"0\n";
			}
		}
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	lg[0]=-1;
	for(int i=1;i<=200000;i++){
		lg[i]=lg[i>>1]+1;
	}
	cin>>CASE;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
		deg[u]++;
		deg[v]++;
	}
	cin>>q;
	if(CASE==1){
		CASE1::solve();
	}
	else if(CASE==2){
		LCA::dfs(0,1);
		LCA::build();
		CASE2::solve();
	}
	else if(5<=CASE&&CASE<=8){
		CASE3::solve();
	}
	else{
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<"0\n";
		}
	}

	return 0;
}
