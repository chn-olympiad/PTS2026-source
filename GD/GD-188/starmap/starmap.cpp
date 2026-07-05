#include "starmap.h"
#include <bits/stdc++.h>
using namespace std; 
void init(int c, int t) {
    return;
}
int g[510][510],G[510][510],deg[510],id[510],ans;
pair<int,int> calc(int n){
	int maxn=-1,id=0;
	for(int i=1;i<=n;i++) if(maxn<deg[i]) id=i,maxn=deg[i];
	return {maxn,id};
}
vector<vector<int>> op;
vector<int> s,ss;
bool flag;
int mm=0;
void dfs(int now,int n,int k){
	if(int(s.size())==k){
		int cnt=0;
		for(auto u:s){
			for(auto v:s){
				if(u>=v) continue;
				if(g[u][v]==0) cnt++;
			}
		}
		if(2*cnt<=k*(k-1)/2) return ;
		if(cnt>mm){
			mm=cnt;
			ss.clear(),ss.shrink_to_fit();
			for(auto i:s) ss.push_back(i);
		}
//		for(auto u:s){
//			for(auto v:s){
//				if(u>=v) continue;
//				if(g[u][v]==0) g[u][v]=g[v][u]=1,ans++;
//				else g[u][v]=g[v][u]=0,ans--;
//			}
//		}
		flag=true;
//		for(auto i:s) cout<<i<<' ';
//		cout<<'\n';
		return ;
	}
	if(now>n) return ;
	if(n-now+1+int(s.size())<k) return ;
	s.push_back(id[now]);
	dfs(now+1,n,k);
	s.pop_back();
	dfs(now+1,n,k);
}
bool find(int n,int k){
	for(int i=1;i<=n;i++){
		deg[i]=0,id[i]=i;
		for(int j=1;j<=n;j++) if(g[i][j]==0) deg[i]++;
	}
	sort(id+1,id+1,[](int aa,int bb){
		return deg[aa]>deg[bb];
	});
	s.clear(),s.shrink_to_fit();
	ss.clear(),ss.shrink_to_fit();
	mm=0;
	flag=false;
	dfs(1,n,k);
	if(!flag) vector<int> ().swap(s);
	return flag;
}
bool t[510];
void starmap(int n, int m, int k, int p, std::vector<int> uu,std::vector<int> vv) {
	if(k==3){
		op.clear(),op.shrink_to_fit();
		for(int i=1;i<=n;i++){
			deg[i]=0;
			for(int j=1;j<=n;j++) g[i][j]=0;
			g[i][i]=1;
		}
		int ans=m;
		for(int i=1;i<=m;i++) g[uu[i-1]][vv[i-1]]=g[vv[i-1]][uu[i-1]]=1;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				G[i][j]=g[i][j];
				if(!g[i][j]){
					deg[i]++;
				}
			}
		}
		while(calc(n).first>=2){
			int u=calc(n).second;
			int tmp=0;
			vector<int> a;
			a.push_back(u);
			for(int i=1;i<=n&&tmp!=2;i++) if(g[u][i]==0) a.push_back(i),tmp++;
			op.push_back(a);
			deg[u]-=2;
	//		cout<<u<<' '<<a[1]<<' '<<a[2]<<'\n';
			g[u][a[1]]=g[u][a[2]]=g[a[2]][u]=g[a[1]][u]=1;
			ans+=2;
			if(g[a[1]][a[2]]==0){
				ans++;
				deg[a[1]]-=2,deg[a[2]]-=2;
				g[a[1]][a[2]]=g[a[2]][a[1]]=1;
			}
			else g[a[1]][a[2]]=g[a[2]][a[1]]=0,ans--;
			
		}
		report(ans);
		if(int(op.size())<=p) for(auto o:op) invert(o);
	}
	else if(n<=8){
		op.clear(),op.shrink_to_fit();
		for(int i=1;i<=n;i++){
			deg[i]=0;
			for(int j=1;j<=n;j++) g[i][j]=0;
			g[i][i]=1;
		}
		ans=m;
		for(int i=1;i<=m;i++) g[uu[i-1]][vv[i-1]]=g[vv[i-1]][uu[i-1]]=1;
		while(1){
			bool f=find(n,k);
			if(!f) break;
			op.push_back(ss);
			for(auto u:ss){
				for(auto v:ss){
					if(u>=v) continue;
					if(g[u][v]==0) g[u][v]=g[v][u]=1,ans++;
					else g[u][v]=g[v][u]=0,ans--;
				}
			}
		}
		report(ans);
		if(int(op.size())<=p) for(auto o:op) invert(o);
	}
	else{
		for(int i=1;i<=n;i++){
			deg[i]=0;
			for(int j=1;j<=n;j++) g[i][j]=0;
			g[i][i]=1;
		}
		int ans=n*(n-1)/2;
		for(int i=1;i<=n;i++){
			deg[i]=t[i]=0;
			for(int j=1;j<=n;j++) if(g[i][j]==0) deg[i]++;
			if(2*deg[i]<=k-1) t[i]=1;
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++) if(t[i]&&t[j]&&g[i][j]==0) ans--;
		}
		report(ans);
	}
	return ;
}
