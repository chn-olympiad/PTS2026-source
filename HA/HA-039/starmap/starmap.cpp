#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int S=510;
int K,N,e[S][S]; 
vector <int> vt;
queue <vector<int> > q;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) e[i][j]=0;
    for(int i=0;i<m;i++) e[u[i]][v[i]]=1;
    for(int i=1;i<=n-k+2;i++) for(int j=i+1;j<=min(n,n-k+3);j++){
    	if(e[i][j]) continue;
    	vt.clear();
    	vt.push_back(i),vt.push_back(j);
    	for(int l=n;l>=1&&vt.size()<k;l--) if(l!=j&&l!=i) vt.push_back(l);
    	sort(vt.begin(),vt.end());
		for(int x=0;x<vt.size();x++) for(int y=x+1;y<vt.size();y++) e[vt[x]][vt[y]]^=1;
		q.push(vt);
	}
	int sum=0;
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) sum+=e[i][j];
	for(int i=n-k+1;i<=n;i++) for(int j=i+1;j<=n;j++) e[i][j]^=1;
	int cnt=0;
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) cnt+=e[i][j];
	if(cnt>sum){
		sum=cnt;
		vt.clear();
		for(int i=n-k+1;i<=n;i++) vt.push_back(i);
		q.push(vt);
	}
	report(sum);
	while(q.size()){
		invert(q.front());
		q.pop();
	}
}
