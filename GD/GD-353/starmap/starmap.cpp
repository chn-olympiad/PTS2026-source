#include "starmap.h"
#include<bits/stdc++.h>
/*提交部分如下 */
const int N=509;
int C,T; 
void init(int c,int t) {
	C=c,T=t;
    return;
}
std::bitset<N>b[N];
int ds[N][N];
std::vector<int>pr;
int Mx,Fr;
void dfs(int n,int k,int rs,int p,int sum){
	if(!p) return;
	int mx=-100,pos=0,ts=0;
	for(int i=0;i<(1<<n);i++){
		int s=rs;
		if(__builtin_popcount(i)!=k) continue;
		std::bitset<N>bs;
		bs.reset();
		int x=i;
		for(int j=1;j<=n;j++){
			if(x&1) bs[j]=1;
			x>>=1;
		}
		int add=0;
		for(int j=1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(bs[j]&&bs[k]){
					if(s&(1<<(ds[j][k]))) add--;
					else add++;
					s^=(1<<(ds[j][k]));
				}
			}
		}
		if(mx<add) pos=i,mx=add,ts=s;
	}
	sum+=mx;
	pr[p]=pos;
	if(sum>Mx) Mx=sum,Fr=p;
	dfs(n,k,ts,p-1,sum);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(C<=2){
    	pr.clear();
    	pr.resize(p+9);
    	Mx=m,Fr=0;
    	memset(ds,0,sizeof(ds));
    	int tot=0,s=0;
    	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ds[i][j]=tot,tot++;
    	for(int i=0;i<m;i++) s|=1<<(ds[u[i]][v[i]]);
    	dfs(n,k,s,p,m);
    	report(Mx);
    	for(int i=p;i>=Fr;i--){
    		std::vector<int>pri;
    		pri.clear();
    		int x=pr[i];
    		for(int j=1;j<=n;j++){
    			if(x&1) pri.push_back(j);
    			x>>=1;
			}
			invert(pri);
		}
	}
	else report(n*(n-1)/2);
}
/*结束*/
