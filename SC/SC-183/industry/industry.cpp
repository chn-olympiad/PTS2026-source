#include<bits/stdc++.h>
using namespace std;

const int N=2e5+5;
int n;
vector<int> e[N];

namespace SUB1{
	int x;
	int calc(int s,int t,int r){
		if(r==1){
			if(s==t) return 1;
			else return 0;
		}
		else if(r==2){
			if(t==x||s==x||s==t) return 1;
			else return 0;
		}
		else{
			return 1;
		}
	}
	void solve1(){
		x=0;
		for(int i=1;i<=n;i++) if(e[i].size()==n-1) x=i;
		int q;cin>>q;while(q--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				cout<<calc(s,t,r)<<endl;
			}
			if(ox==1&&oy==0){
				if(s==t) cout<<calc(s,t,r)<<endl;
				else if(s==x||t==x) cout<<calc(s,t,r)+calc(t,t,r)<<endl;
				else cout<<calc(s,t,r)+calc(x,t,r)+calc(t,t,r)<<endl;
			}
			if(ox==0&&oy==1){
				if(s==t) cout<<calc(s,t,r)<<endl;
				else if(s==x||t==x) cout<<calc(s,t,r)+calc(s,s,r)<<endl;
				else cout<<calc(s,t,r)+calc(s,x,r)+calc(s,s,r)<<endl;
			}
			if(ox&&oy){
				if(s==t) cout<<calc(s,t,r)<<endl;
				else if(s==x||t==x) cout<<calc(s,t,r)+calc(t,s,r)+calc(s,s,r)+calc(t,t,r)<<endl;
				else cout<<calc(s,t,r)+calc(t,s,r)+calc(s,s,r)+calc(t,t,r)+calc(x,x,r)+calc(s,x,r)+calc(x,s,r)+calc(x,t,r)+calc(t,x,r)<<endl;
			}
		}
	}
}
namespace SUB2{
	int f[N][21],dep[N];
	void dfs(int x,int fa){
		f[x][0]=fa;
		for(int i=1;i<=20;i++) f[x][i]=f[f[x][i-1]][i-1];
		for(int i:e[x]){
			if(i==fa) continue;
			dep[i]=dep[x]+1;
			dfs(i,x);
		}
	}
	int LCA(int x,int y){
		if(dep[x]<dep[y]) swap(x,y);
		for(int i=20;i>=0;i--){
			if(dep[f[x][i]]>=dep[y]) x=f[x][i];
		}
		if(x==y) return x;
		for(int i=20;i>=0;i--){
			if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
		}
		return f[x][0];
	}
	int dis(int x,int y){
		return dep[x]+dep[y]-2*dep[LCA(x,y)];
	}
	void solve(){
		dep[1]=1;
		dfs(1,0);
		int q;cin>>q;while(q--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy){
				cout<<dis(s,t)+1<<endl;
			}
			else if(ox||oy){
				cout<<1<<endl;
			}
			else{
				if(s==t) cout<<1<<endl;
				else cout<<0<<endl;
			}
		}
	}
}
namespace SUB3{
	const int N=5005;
	vector<int> son[N];
	int cnt[N],td[N];
	void dfs(int x,int fa){
		if(fa!=0&&e[x].size()==1) cnt[x]=1;
		for(int i:e[x]){
			if(i==fa) continue;
			son[x].push_back(i);
			dfs(i,x);
			cnt[x]+=cnt[i];
		}
	}
	int cmp(int x,int y){
		if(!td[x]) td[x]=1,sort(son[x].begin(),son[x].end(),cmp);
		if(!td[y]) td[y]=1,sort(son[y].begin(),son[y].end(),cmp);
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			int res=cmp(son[x][i],son[y][i]);
			if(res!=2) return res;
		}
		if(son[x].size()==son[y].size()) return 2;
		return son[x].size()>son[y].size();
	}
	int p[N][N],rnk[N][N];
	void solve(){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) son[j].clear(),p[i][j]=j,td[j]=0;
			dfs(i,0);
			sort(p[i]+1,p[i]+n+1,cmp);
			int rk=0,len=0;
			for(int j=1;j<=n;j++){
				if(cmp(p[i][j],p[i][j-1])!=2) rk+=len,len=0;
				rnk[i][p[i][j]]=rk+1;
				len++;
			}
		}
		int q;cin>>q;while(q--){
			int s,t,r,o;cin>>s>>t>>o>>o>>r;
			if(rnk[s][t]<=r) cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
}
namespace SUB4{
	vector<int> son[N];
	int cnt[N],td[N];
	void dfs(int x,int fa){
		if(fa!=0&&e[x].size()==1) cnt[x]=1;
		for(int i:e[x]){
			if(i==fa) continue;
			son[x].push_back(i);
			dfs(i,x);
			cnt[x]+=cnt[i];
		}
	}
	int cmp(int x,int y){
		if(!td[x]) sort(son[x].begin(),son[x].end(),cmp),td[x]=1;
		if(!td[y]) sort(son[y].begin(),son[y].end(),cmp),td[y]=1;
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			int res=cmp(son[x][i],son[y][i]);
			if(res!=2) return res;
		}
		if(son[x].size()==son[y].size()) return 2;
		return son[x].size()>son[y].size();
	}
	int rk[N];
	void solve(){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) son[j].clear(),td[j]=0;
			dfs(i,0);
			rk[i]=0;
			for(int j=1;j<=n;j++){
				if(i==j) continue;
				if(!rk[i]||cmp(rk[i],j)==1) rk[i]=j;
			}
		}
		int q;cin>>q;while(q--){
			int s,t,r,o;cin>>s>>t>>o>>o>>r;
			if(rk[s]==t||s==t) cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
}

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int _;cin>>_;
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(_==1){
		SUB1::solve1();
	}
	else if(_==2){
		SUB2::solve();
	}
	else if(_==4||_==5){
		SUB4::solve();
	}
	else{
		SUB3::solve();
	}
	return 0;
}