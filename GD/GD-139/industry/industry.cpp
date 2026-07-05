#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
bool MB1;
const int N=2e5+10;
vector<int> p[N];
int n,m; 
namespace solve1{
	int root;
	int dep[N],fa[N];
	void dfs(int x,int f){
		dep[x]=dep[f]+1;fa[x]=f;
		for(int i=0;i<p[x].size();i++){
			int y=p[x][i];
			if(y==f) continue;
			dfs(y,x);
		}
	}
	vector<int> get(int x,int y){
		vector<int> q;
		while(x!=y){
			if(dep[x]<dep[y]) q.push_back(y),y=fa[y];
			else q.push_back(x),x=fa[x];
		}
		q.push_back(x);
		return q;
	}
	void solve(){
		cin>>m;
		if(n==2) root=1;
		for(int i=1;i<=n;i++){
			if(p[i].size()>p[root].size()) root=i;
		}
		dfs(root,0);
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> p1,p2;
			p1.clear(),p2.clear();
			if(ox==1) p1=get(s,t);
			else p1.push_back(s);
			if(oy==1) p2=get(s,t);
			else p2.push_back(t);
			int ans=0;
			if(n==2){
				if(p1.size()==2&&p2.size()==2){
					if(r==1) cout<<2<<endl;
					else cout<<4<<endl;
				}
				else if(p1.size()==2||p2.size()==2){
					if(r==1) cout<<1<<endl;
					else cout<<2<<endl;
				}
				else if(s==t){
					cout<<1<<endl;					
				}
				else cout<<(r==2)<<endl;
				continue;
			}
			for(int i=0;i<p1.size();i++){
				int x=p1[i];
				for(int j=0;j<p2.size();j++){
					int y=p2[j];
					if(x==root){
						if(y==root) ans+=(r>=1);
						else ans+=(r>=2);
					}
					else{
						if(y==x) ans+=(r>=1);
						else if(y==root) ans+=(r>=2);
						else ans+=(r>=3);
					}
				}
			} 
			cout<<ans<<endl;
		}
	}
}
namespace solve2{
	int dep[N],fa[N][22]; 
	void dfs(int x,int f){
		dep[x]=dep[f]+1,fa[x][0]=f;
		for(int i=1;i<=20;i++) fa[x][i]=fa[fa[x][i-1]][i-1];
		//cout<<x<<" "<<f<<" "<<dep[x]<<endl;
		for(int i=0;i<p[x].size();i++){
			int y=p[x][i];
			if(y!=f) dfs(y,x);
		}
		
	}
	int LCA(int x,int y){
		if(dep[x]<dep[y]) swap(x,y);
		//cout<<"now is"<<dep[x]<<" "<<dep[y]<<endl;
		//cout<<x<<" "<<dep[x]<<" "<<fa[x][4]<<" "<<dep[fa[x][4]]<<endl;
		for(int i=20;i>=0;i--) if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
		//cout<<dep[x]<<" "<<dep[y]<<endl;
		if(x==y) return x;
		for(int i=20;i>=0;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
		return fa[x][0];
	}
	void solve(){
		cin>>m;
		dfs(1,0);
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1){
				cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<endl;
				//cout<<dep[s]<<" "<<dep[t]<<" "<<dep[LCA(s,t)]<<endl;
			}
			else if(ox==1||oy==1||s==t) cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
}
namespace solve3{
	vector<int> q[N];
	int dep[N],id[N],rk[N],qp[N],lmx[N];
	void clear(){
		for(int i=1;i<=n;i++) q[i].clear(),	dep[i]=id[i]=rk[i]=qp[i]=lmx[i]=0;
	}
	bool cmp(int x,int y){
		return lmx[x]<lmx[y];
	}
	bool cmps(int x,int y){
		return x>y;
	}
	bool cmpz(int x,int y){
		for(int i=0;i<min(q[x].size(),q[y].size());i++){
			if(q[x][i]!=q[y][i]) return q[x][i]<q[y][i];
		}
		return q[x].size()<q[y].size();
	}
	void dfs(int x,int f){
		dep[x]=dep[f]+1;
		lmx[x]=1;
		for(int i=0;i<p[x].size();i++){
			int y=p[x][i];
			if(y==f) continue;
			dfs(y,x);
			lmx[x]=max(lmx[x],lmx[y]+1);
		}
	}
	int check(int x,int y){
		for(int i=0;i<min(q[x].size(),q[y].size());i++){
			if(q[x][i]!=q[y][i]){
				return (q[x][i]<q[y][i]?-1:1);
			}
		}
		if(q[x].size()==q[y].size()) return 0;
		else if(q[x].size()<q[y].size()) return -1;
		return 1;
	}
	void get(int rt){
		dfs(rt,0);
		for(int i=1;i<=n;i++) id[i]=i;
		sort(id+1,id+1+n,cmp);
		for(int i=1;i<=n;i++){
			int r=i;
			while(r+1<=n&&lmx[id[r+1]]==lmx[id[i]]) r++;
			int cnt=0;
			for(int k=i;k<=r;k++){
				for(int j=0;j<p[id[k]].size();j++){
					int y=p[id[k]][j];
					if(lmx[y]<lmx[id[k]]) q[id[k]].push_back(rk[y]);
				}
				sort(q[id[k]].begin(),q[id[k]].end(),cmps);
				qp[++cnt]=id[k];
			}
			sort(qp+1,qp+1+cnt,cmpz);
			int rkid=1;
			for(int i=1;i<=cnt;i++){
				int r=i;
				while(r+1<=n&&check(qp[r+1],qp[i])==0) r++;				
				for(int j=i;j<=r;j++) rk[qp[j]]=rkid;
				rkid+=r-i+1;
				i=r;
			}
			i=r;
		}
	}
	void solve(){
		int m;cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			get(s);
			int ans=0;
			for(int i=1;i<=n;i++){
				if(lmx[i]>lmx[t]||(lmx[i]==lmx[t]&&check(i,t)==1)) ans++;
			}
			ans++;
			cout<<ans<<endl;
			//ans+=rk[t];
			cout<<(ans<=r)<<endl;
			clear();
		}
	}
}
bool MB2;
void start(){
	#ifdef GNF
	freopen("1.in","r",stdin);
	//freopen("2.out","w",stdout);
	#endif
}
void end(){
	cerr<<endl;
	cerr<<fixed<<setprecision(3)<<abs(&MB2-&MB1)/1024.0/1024.0<<"MB"<<endl;
	cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	start();
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c;cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		p[x].push_back(y);
		p[y].push_back(x);
	}
	
	if(c==1) solve1::solve();
	else if(c==2) solve2::solve();
	else solve3::solve();
	end();
}

