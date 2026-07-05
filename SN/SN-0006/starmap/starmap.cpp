#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=5e2+5;
vector<int> ans[N*N];
struct node{
	int i,j,k;
};
queue<node> q;
int tot,nn,K,P,g[N][N],v[N];
void init(int c, int t) {
    return;
}
void add2(int x,int y){
	tot++;
	ans[tot].push_back(x);
	ans[tot].push_back(y);
	g[x][y]=g[y][x]=0;
}
void add3(int x,int y,int z){
	if(K==3){
		tot++;
		ans[tot].push_back(x);
		ans[tot].push_back(y);
		ans[tot].push_back(z);
	}else{
		vector<int> t;
		for(int i=1;i<=nn;i++){
			if(i!=x && i!=y && i!=z) t.push_back(i);
			if(t.size()+2==K) break;
		}
		tot++;
		ans[tot].push_back(x);
		ans[tot].push_back(y);
		for(int xx:t) ans[tot].push_back(xx);
		tot++;
		ans[tot].push_back(y);
		ans[tot].push_back(z);
		for(int xx:t) ans[tot].push_back(xx);
		tot++;
		ans[tot].push_back(x);
		ans[tot].push_back(z);
		for(int xx:t) ans[tot].push_back(xx);
	}
	g[x][y]^=1,
	g[y][x]^=1,
	g[y][z]^=1,
	g[z][y]^=1,
	g[x][z]^=1,
	g[z][x]^=1;
	for(int i=1;i<=nn;i++){
		q.push({x,y,i});
		q.push({y,z,i});
		q.push({x,z,i});
	}
//	cout<<x<<' '<<y<<' '<<z<<'\n'; 
//	int ans=0;
//	for(int i=1;i<=nn;i++){
//		for(int j=i+1;j<=nn;j++) if(g[i][j]) ans++;
//	}
//	cerr<<ans<<' ';
}
void mytriple(){
	for(int i=1;i<=nn;i++){
		for(int j=i+1;j<=nn;j++){
			for(int k=j+1;k<=nn;k++){
				if(g[i][j]+g[j][k]+g[i][k]>=2) q.push({i,j,k});
			}
		}
	}
	while(!q.empty()){
		node t=q.front();q.pop();
		int i=t.i,j=t.j,k=t.k;
		if(i==j || j==k || i==k) continue;
		if(g[i][j]+g[j][k]+g[i][k]>=2) add3(i,j,k);
	}
}
bool mybett(){
//	return 0;
	if(K&1) return 0;
	memset(v,0,sizeof(v));
	vector<int> t;
	bool fl=0;
	for(int i=1;i<=nn;i++){
		if(v[i]) continue;
		for(int j=1;j<=nn;j++){
			if(v[j] || i==j) continue;
			if(g[i][j]){
				v[i]=v[j]=1;
				t.push_back(i);
				t.push_back(j);
				if(t.size()==K){
					fl=1;
					break;
				}
			}
		}
		if(fl) break;
	}
//	for(int x:t) cerr<<x<<' ';
//	cerr<<'\n';
//	for(int i=1;i<=nn;i++){
//		for(int j=1;j<=nn;j++){
//			cout<<g[i][j]<<' ';
//		}
//		cout<<'\n';
//	}
	if(t.size()>K/2){
		int lim=K-t.size();
		for(int i=1;i<=nn;i++) if(!v[i] && lim) t.push_back(i),lim--; 
		tot++;
		for(int x:t) ans[tot].push_back(x);
		for(int x:t){
			for(int y:t){
				if(x<y) g[x][y]^=1,g[y][x]^=1;
			}
		}
//		cerr<<g[1][10]<<' ';
		return 1;
	}
	return 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
//    cerr<<K<<' '<<n<<'\n';
    for(int i=1;i<=tot;i++) ans[i].clear();
    tot=0;
    memset(g,0,sizeof(g));
    for(int i=1;i<=n;i++)
    	for(int j=1;j<=n;j++) g[i][j]=1;
    for(int i=0;i<u.size();i++)
    	g[u[i]][v[i]]=g[v[i]][u[i]]=0;
    K=k;nn=n;P=p;
    if(k==2){
	   	for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(g[i][j]) add2(i,j);
			}
		}
	}else if(k==3){
		do{
			mytriple();
		}while(mybett());
	}else{
		report(n*(n-1)/2);
		return;
	}
	int cnt=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(!g[i][j]) cnt++;
		}
	}
	report(cnt);
	for(int i=1;i<=min(p,tot);i++) invert(ans[i]);
}
