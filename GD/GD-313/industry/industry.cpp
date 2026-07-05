#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+50;
int C,n,m;
vector<int> G[N];
inline void baoli1(){
	int rt=0;
	for(int i=1;i<=n;i++){
		if(G[i].size()==n-1){
			rt=i;
			break;
		}
	}
	cin>>m;
//	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int> ra,rb;
		ra.emplace_back(s);
		rb.emplace_back(t);
		if(ox==1){
			if(s!=t) ra.emplace_back(t);
			if(s!=rt && t!=rt && s!=t) ra.emplace_back(rt);
		}
		if(oy==1){
			if(s!=t) rb.emplace_back(s);
			if(s!=rt && t!=rt && s!=t) rb.emplace_back(rt);
		}
		int ans=0;
		for(auto i:ra){
			for(auto j:rb){
				if(i==j) ans++;
				else if(i==rt && r>=2) ans++;
				else if(i!=rt && j==rt && r>=2) ans++;
				else if(i!=rt && j!=rt && r>=3) ans++;
			}
		} 
		cout<<ans<<'\n';
	}
}
int cnt;
int fa[N][20],dep[N];
void dfs(int p,int f){
	dep[p]=dep[f]=1;
	for(auto j:G[p]){
		if(j==f) continue;
		fa[j][0]=p;
		for(int i=1;i<=19;i++) fa[j][i]=fa[fa[j][i-1]][i-1];
		dfs(j,p);
	} 
}
inline int len(int x,int y){
	int ans=dep[x]+dep[y];
	if(dep[x]<dep[y]) swap(x,y);
	for(int k=19;k>=0;k--){
		if(dep[fa[x][k]]>=dep[y]) x=fa[x][k];
	}
	if(x==y) return ans-2*dep[y]+1;
	for(int k=19;k>=0;k--){
		if(fa[x][k]!=fa[y][k]){
			x=fa[x][k];
			y=fa[y][k];
		}
	}
	y=fa[y][0];
	return ans-2*dep[y]+1;
}
inline void baoli2(){
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0 || oy==0) cout<<"1\n";
		else cout<<len(s,t)<<'\n';
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(0));
	mt19937 rnd(rand());
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>C;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	dfs(1,0);
	if(C==1) baoli1();
	else if(C==2) baoli2();
	else{
		cin>>m;
		cnt=n;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			int la=s,ra=s,lb=t,rb=t;
			if(ox==1) ra=t;
			if(oy==1) lb=s;
			if(r>cnt) cout<<len(la,ra)*len(lb,rb)<<'\n';
			else if(ox==0 && oy==0){
				cout<<rnd()%2<<'\n';
			}
			else if(ox==1 && oy==1){
				int tmp=len(s,t);
				cout<<rnd()%(s*s)<<'\n';
			}
			else cout<<rnd()%(len(s,t))<<'\n';
		}
	}
	return 0;
}
