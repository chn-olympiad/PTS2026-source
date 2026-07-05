#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m;
vector<int> a[N];
int d[N],f[N][30];
void dfs(int u,int fa){
	d[u]=d[fa]+1;
	f[u][0]=fa;
	for(int i=1;(1<<i)<=d[u];i++){
		f[u][i]=f[f[u][i-1]][i-1];
	}
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
			dfs(v,u);
		}
	}
}
int siz[N];
void dfs1(int u,int fa){
	siz[u]=1;
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
			dfs1(v,u);
			siz[u]+=siz[v]*2;
		}
	}
}
int lca(int u,int v){
	if(d[u]<d[v]) swap(u,v);
	for(int i=25;i>=0;i--){
		if(d[u]-(1<<i)>=d[v]){
			u=f[u][i];
		}
	}
	if(u==v) return u;
	for(int i=25;i>=0;i--){
		if(f[u][i]!=f[v][i]){
			u=f[u][i];
			v=f[v][i];
		}
	}
	return f[u][0];
}
bool cmp(int x,int y){
	return siz[x]>siz[y];
}
vector<int> ans[N];
int main(){
//	freopen("industry.in","r",stdin);
//	freopen("industry.out","w",stdout);
	
	
	
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	int f1=0,p=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
		if(a[u].size()==n-1||a[v].size()==n-1) f1=1;
		if(a[u].size()==n-1) p=u;
		if(a[v].size()==n-1) p=v;
	}
	dfs(1,0);
	if(n<=2000){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				ans[i].push_back(j);
			}
			dfs1(i,0);
			sort(ans[i].begin(),ans[i].end(),cmp);
		}
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<1<<"\n";
			continue;
		}
		if(r==1){
			if(ox==0&&oy==0){
				if(s==t){
					cout<<1<<"\n";
				}else{
					cout<<0<<"\n";
				}
			}
			if(ox==0&&oy==1){
				cout<<1<<"\n";
			}
			if(ox==1&&oy==0){
				cout<<1<<"\n";
			}
			if(ox==1&&oy==1){
				int lcaa=lca(s,t);
				int sum=d[s]+d[t]-d[lcaa]*2;
				cout<<sum+1<<"\n";
			}
			continue;
		}
		if(f1){
			
			if(s!=p&&t!=p){
				if(ox==1&&oy==1){
					if(r>=3){
						cout<<9<<"\n";
					}
					if(r==2){
						cout<<7<<"\n";
					}
				}
				if(ox==0&&oy==1){
					if(r>=3){
						cout<<3<<"\n";
					}
					if(r==2){
						cout<<2<<"\n";
					}
				}
				if(ox==1&&oy==0){
					if(r>=3){
						cout<<3<<"\n";
					}
					if(r==2){
						cout<<2<<"\n";
					}
				}
				if(ox==0&&oy==0){
					if(r>=3){
						cout<<1<<"\n";
					}
					if(r==2){
						cout<<0<<"\n";
					}
				}
			}else{
				if(ox==1&&oy==1){
					cout<<4<<"\n";
				}
				if(ox==0&&oy==1){
					cout<<2<<"\n";
				}
				if(ox==1&&oy==0){
					cout<<2<<"\n";
				}
				if(ox==0&&oy==0){
					cout<<1<<"\n";
				}
			}
			continue;
		}
		if(ox==0&&oy==0){
			int f12=1;
			for(int i=0;i<r;i++){
				if(ans[s][i]==t) f12=0,cout<<1<<"\n";
			}
			if(f12) cout<<0<<"\n";
		}
	}
	return 0;
}

