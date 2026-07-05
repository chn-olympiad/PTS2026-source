#include<iostream>
#include<queue>
#include<vector>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
const int N=1e5+5;
int c;
int n,m;
vector<int> e[N];
int js[N];
bool pd_A;
int vis_A;
int s,t,ox,oy,r;
void A(){
	if(ox==0&&oy==0){
		if(s==t) cout<<"1\n";
		else if(s==vis_A||t==vis_A){
			if(r>1) cout<<"1\n";
			else cout<<"0\n";
		}
		else{
			if(r>2) cout<<"1\n";
			else cout<<"0\n";
		}
	}
	else if(ox==1&&oy==1){
		if(s==t) cout<<"1\n";
		else if(s==vis_A||t==vis_A){
			if(r>1) cout<<"4\n";
			else cout<<"2\n";
		}
		else{
			if(r>2) cout<<"9\n";
			else if(r>1) cout<<"7\n";
			else cout<<"3\n";
		}
	}
	else{
		if(s==t) cout<<"1\n";
		else if(s==vis_A||t==vis_A){
			if(r>1) cout<<"2\n";
			else cout<<"1\n";
		}
		else{
			if(r>2) cout<<"3\n";
			else if(r>1) cout<<"2\n";
			else cout<<"1\n";
		}
	}
	return ;
}
int deep[N];
int f[N];
bool vis[N];
void bfs(){
	queue<int> q;
	q.push(1);
	vis[1]=1,deep[1]=1;
	while(q.size()){
		int u=q.front();
		q.pop();
		for(int i=0;i<e[u].size();i++){
			if(vis[e[u][i]]) continue;
			f[e[u][i]]=u,vis[e[u][i]]=1;
			deep[e[u][i]]=deep[u]+1;
			q.push(e[u][i]);
		}
	}
}
int lca(int a,int b){
	if(a==b) return a;
	if(deep[a]==deep[b]) return lca(f[a],f[b]);
	if(deep[a]<deep[b]) swap(a,b);
	return lca(f[a],b);
}
vector<int> vec[N];
int ans[2005][2005];
bool viss[N];
void dfs(int u){
	int sum=0;
	for(int i=0;i<e[u].size();i++){
		if(viss[e[u][i]]) continue;
		viss[e[u][i]]=1;
		dfs(e[u][i]);
		for(int j=0;j<vec[e[u][i]].size();j++) vec[u].push_back(vec[e[u][i]][j]-1);
		sum++;
	}
	if(!sum) vec[u].push_back(-1);
	return ;
}
map<int,map<int,int> > mapp; 
int main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		mapp[u][v]=1;
		mapp[v][u]=1;
		js[u]++,js[v]++;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
		if(js[i]==(n-1)){
			pd_A=1,vis_A=i;
			break;
		}
	cin>>m;
	if(n<=200){
		for(int i=1;i<=n;i++){
			int bj[N];
			for(int j=1;j<=n;j++) bj[j]=j,vec[j].clear(),viss[j]=0;
			viss[i]=1;
			dfs(i);
			
			for(int j=1;j<=n;j++){
				int ll=vec[j].size();
				sort(vec[j].begin(),vec[j].end());
			}
			for(int j=1;j<=n;j++){
				for(int k=j+1;k<=n;k++){
					if(vec[j]>vec[k]){
						swap(vec[j],vec[k]);
						swap(bj[j],bj[k]);
					}
				}
			}
			
			for(int j=1;j<=n;j++){
				if(vec[j]==vec[j-1]) ans[i][bj[j]]=ans[i][bj[j-1]];
				else ans[i][bj[j]]=j;
			}
		}
	}
	else bfs(); 
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(pd_A) A();
		else if(n<=200&&ox==0&&oy==0){
			if(ans[s][t]<=r) cout<<"1\n";
			else cout<<"0\n";
		}
		else if(r==1){
			int len=deep[s]+deep[t]-2*deep[lca(s,t)]+1;
			if(ox==1&&oy==1) cout<<len<<"\n";
			else if(ox==1||oy==1||s==t) cout<<"1\n";
			else cout<<"0\n";
		}
		else if(r==2){
			if(mapp[s][t]==1||s==t) cout<<"1\n";
			else cout<<"0\n";
		}
	}
	return 0;
}
