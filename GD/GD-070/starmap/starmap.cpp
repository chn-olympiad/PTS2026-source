#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int a[510][510],ans;
vector<vector<int> > out;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	ans=0;out.clear();
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=0;
	for(int i=0;i<m;i++) a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++){
    	for(int j=1,k=0;j<=n;j++){
    		if(j==i) continue ;
    		if(a[i][j]==0){
    			if(k==0) k=j;
    			else{
    				//cout<<i<<' '<<j<<' '<<k<<endl;
    				out.push_back(vector<int>{i,j,k});
    				
    				a[i][j]=a[j][i]=a[k][i]=a[i][k]=1;a[j][k]^=1;a[k][j]^=1;
    				k=0;
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			ans+=a[i][j];
		}
	}
	report(ans);
	for(int i=0;i<out.size();i++) invert(out[i]);
	return ;
}


