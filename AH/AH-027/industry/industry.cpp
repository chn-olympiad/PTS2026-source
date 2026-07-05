#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<cstdlib>
#include<vector>
using namespace std;
typedef long long ll;
const int maxn=1000050;
int c,n,u[maxn],v[maxn],m,ru[maxn],d[maxn],rt;
vector<int> g[maxn];
int f[25][maxn];
int h[maxn],son[maxn],sec[maxn],ff[maxn];
void dfs(int x,int fa){
	f[0][x]=fa;d[x]=d[fa]+1;
	for(auto y:g[x]){
		if(y!=fa)dfs(y,x);
	}
}
void init(){
	for(int k=1;k<=20;k++){
		for(int i=1;i<=n;i++){
			f[k][i]=f[k-1][f[k-1][i]];
		}
	}
}
int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	for(int k=20;k>=0;k--){
		if(d[f[k][x]]>=d[y]){
			x=f[k][x];
		}
	}
	if(x==y)return x;
	for(int k=20;k>=0;k--){
		if(f[k][x]!=f[k][y]){
			x=f[k][x],y=f[k][y];
		}
	}
	return f[0][x];
}
int dis(int x,int y){
	int dd=lca(x,y);
	return d[x]+d[y]-d[dd]-d[f[0][dd]];
}
int check(int x,int y){
	if(x==y)return 1;
	if(y==rt)return 2;
	if(x==rt)return 2;
	return 3;
}
void dfs2(int x,int fa){
	for(auto y:g[x]){
		if(y==fa)continue;
		dfs2(y,x);
		if(h[y]>h[son[x]]){
			sec[x]=son[x];
			son[x]=y;
		}
		else if(h[y]>h[sec[x]]){
			sec[x]=y;
		}
		h[x]=max(h[x],h[y]);
	}h[x]++;
}
void dfs3(int x,int fa){
	for(auto y:g[x]){
		if(y==fa)continue;
		int hh=h[son[x]]+1,id=son[x];
		if(y==son[x]){
			hh=h[sec[x]]+1,id=sec[x];
		}
		hh=max(hh,ff[x]+1);
		ff[y]=hh;
	}
	for(auto y:g[x]){
		if(y==fa)continue;
		dfs3(y,x);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	//ios::sync_with_stdio(false);
	//cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u[i]>>v[i];
		ru[u[i]]++,ru[v[i]]++;
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
	}
	for(int i=1;i<=n;i++){
		if(ru[i]==n-1)rt=i;
	}
	if(c==2){
		dfs(1,0);
		init();
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy){
				cout<<dis(s,t)<<endl;
			}else if(ox&&(!oy)){
				cout<<1<<endl;
			}else if((!ox)&&oy){
				cout<<1<<endl;
			}else{
				if(s==t)cout<<1<<endl;
				else cout<<0<<endl;
			}
		}
		return 0;
	}
	int cnt=0;
	if(c==1){
		//cout<<"ss";
		cin>>m;
		while(m--){cnt++;
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> a,b;int ans=0;
			a.clear(),b.clear();
			a.push_back(s),b.push_back(t);
			if(ox){
				if(s!=t)a.push_back(t);
				if(s!=rt&&t!=rt)a.push_back(rt);
			}
			if(oy){
				if(s!=t)b.push_back(s);
				if(s!=rt&&t!=rt)b.push_back(rt);
			}
			for(auto x:a){
				for(auto y:b){
					if(check(x,y)<=r){
						ans++;
					}
				}
			}
			cout<<ans<<endl;
		}
		return 0;
	}
	if(c==3||c==4){
		dfs(1,0);
		dfs2(1,0);
		dfs3(1,0);
		/*for(int i=1;i<=n;i++){
			cout<<son[i]<<' '<<sec[i]<<' '<<h[i]<<' '<<h[son[i]]<<endl;
		}*/
		cin>>m;
		while(m--){cnt++;
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(t==s){
				cout<<1<<endl;continue;
			}
			if(f[0][t]!=s&&f[0][s]!=t){
				cout<<0<<endl;continue;
			}
			//cout<<h[t]<<' '<<h[son[s]]<<'*';
			if(t==son[s]||h[t]==h[son[s]]||(f[0][s]==t&&ff[s]>=h[son[s]])){
				cout<<1<<endl;continue;
			}
			cout<<0<<endl;
		}
		return 0;
	}
	return 0;
}
