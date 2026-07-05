#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
template<typename T>
void chkmx(T &x,const T y){if(x<y)x=y;}
template<typename T>
void chkmn(T &x,const T y){if(y<x)x=y;}
typedef long long ll;
#define pu push_back
#define rsz resize
void init(int c, int t) {
	return;
}

queue<int> q;
#define fi first
#define se second
int a[10][10],b[10][10],n;
int Code(){
	int c=0,ret=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++,c++){
			if(b[i][j]) ret+=(1<<c);
		}
	}
	return ret;
}
void DeCode(int x){
	int c=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++,c++){
			if(x>>c&1) a[i][j]=1;
			else a[i][j]=0;
		}
	}
}
#define ppc __builtin_popcount
unordered_map<int,int> vis;
unordered_map<int,pair<int,int>> lst;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=0;i<10;i++) for(int j=0;j<10;j++) a[i][j]=b[i][j]=0;
	vis.clear();lst.clear();
	
	::n=n;
	while(!q.empty()) q.pop();
	for(int i=0;i<m;i++){
		if(u[i]>v[i]) swap(u[i],v[i]);
		b[u[i]][v[i]]=1;
	}
	int bg=Code();
	q.push(bg);
	int ans=bg;
	vis[bg]=1;
	// lst[q.front()]=0;
	while(!q.empty()){
		int x=q.front();
		DeCode(x);q.pop();
		for(int i=0;i<(1<<n);i++){
			if(ppc(i)!=k) continue;
			for(int j=1;j<=n;j++) for(int ik=1;ik<=n;ik++) b[j][ik]=a[j][ik];
			for(int j=0;j<n;j++) if(i>>j&1)
				for(int ik=j+1;ik<n;ik++) if(i>>ik&1)
					b[j+1][ik+1]^=1;
			int p=Code();
			// printf("%d \n",p);
			// for(int j=1;j<=n;j++,printf("\n")){
			// 	for(int k=1;k<=n;k++) printf("%d ",b[j][k]);
			// }
			if(vis.count(p)) continue;
			// printf("%d %d %d\n",x,i,p);
			// if(x==2&&p==7){
			// 	printf("\n");
			// 	for(int j=1;j<=n;j++,printf("\n")){
			// 		for(int k=1;k<=n;k++) printf("%d ",b[j][k]);
			// 	}
			// 	for(int j=1;j<=n;j++,printf("\n")){
			// 		for(int k=1;k<=n;k++) printf("%d ",a[j][k]);
			// 	}
			// 	printf("\n");
			// }
			vis[p]=1;lst[p]={x,i};
			q.push(p);
			if(ppc(p)>ppc(ans)) ans=p;
		}
	}
	report(ppc(ans));//cerr<<ans<<"\n";
	while(ans!=bg){
		pair<int,int> p=lst[ans];
		ans=p.fi;
		vector<int> s(k);
		int tot=0;
		for(int i=0;i<n;i++) if(p.se>>i&1) s[tot++]=i+1;
		// cerr<<p.se<<"\n";
		invert(s);
	}
}
