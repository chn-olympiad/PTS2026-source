#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=1e5+10;
int n,m,rt,du[N];
int dep[N],anc[N][20];
vector<int> e[N];
void add(int u,int v){e[u].push_back(v);}
int F(int x,int y){
	if(x==rt){
		if(y==rt) return 1;
		else return 2;
	}
	else{
		if(x==y) return 1;
		else if(y==rt) return 2;
		else return 3;
	}
}
void dfs(int u,int fa){
	anc[u][0]=fa;
	dep[u]=dep[fa]+1;
	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
}
int LCA(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=18;i>=0;i--)
		if(dep[anc[u][i]]>=dep[v]) 
			u=anc[u][i];
	if(u==v) return u;
	for(int i=18;i>=0;i--)
		if(anc[u][i]!=anc[v][i])
			u=anc[u][i],v=anc[v][i];
	return anc[u][0];
} 
int dis(int x,int y){return dep[x]+dep[y]-2*dep[LCA(x,y)]+1;}
void solve(int c){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v),add(v,u);
		du[u]++,du[v]++;
	}
	if(c==1){
		for(int i=1;i<=n;i++)
			if(du[i]==n-1) rt=i;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				ans+=(F(s,t)<=r);
			}
			if(ox==1&&oy==0){
				if(s==t){
					ans+=(F(s,t)<=r);
				}
				else if(s==rt||t==rt){
					ans+=(F(s,t)<=r);
					ans+=(F(t,t)<=r);
				}
				else{
					ans+=(F(s,t)<=r);
					ans+=(F(rt,t)<=r);
					ans+=(F(t,t)<=r);
				}
			}
			if(ox==0&&oy==1){
				if(s==t){
					ans+=(F(s,t)<=r);
				}
				else if(s==rt||t==rt){
					ans+=(F(s,s)<=r);
					ans+=(F(s,t)<=r);
				}
				else{
					ans+=(F(s,s)<=r);
					ans+=(F(s,rt)<=r);
					ans+=(F(s,t)<=r);
				}
			}
			if(ox==1&&oy==1){
				if(s==t){
					ans+=(F(s,t)<=r);
				}
				else if(s==rt||t==rt){
					ans+=(F(s,s)<=r);
					ans+=(F(s,t)<=r);
					ans+=(F(t,s)<=r);
					ans+=(F(t,t)<=r);
				}
				else{
					ans+=(F(s,s)<=r);
					ans+=(F(s,t)<=r);
					ans+=(F(s,rt)<=r);
					ans+=(F(t,s)<=r);
					ans+=(F(t,t)<=r);
					ans+=(F(t,rt)<=r);
					ans+=(F(rt,s)<=r);
					ans+=(F(rt,t)<=r);
					ans+=(F(rt,rt)<=r);
				}
			}
			cout<<ans<<endl;
		}
		return;
	}
	if(c==2){
		dfs(1,1);
		for(int j=1;j<=18;j++)
			for(int i=1;i<=n;i++)
				anc[i][j]=anc[anc[i][j-1]][j-1];
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t) cout<<"1"<<endl;
				else cout<<"0"<<endl;
			}
			if(ox==0&&oy==1){
				cout<<"1"<<endl;
			}
			if(ox==1&&oy==0){
				cout<<"1"<<endl;
			}
			if(ox==1&&oy==1){
				cout<<dis(s,t)<<endl;
			}
		}
		return;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	solve(c);
	return 0;
} 
