#include "starmap.h"
#include<cstring>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=24;
bool G[N][N];
int calc(int u){
	int res=0;
	while(u) res+=(u&1),u>>=1;
	return res;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	memset(G,0,sizeof(G));int ans=0;
    for(int i=0;i<m;i++) G[u[i]-1][v[i]-1]=G[v[i]-1][u[i]-1]=1; 
    for(int st1=0;st1<(1<<n);st1++){
    	for(int st2=0;st2<(1<<n);st2++){
    		int r=0;
    		for(int i=0;i<n;i++)
    			for(int j=0;j<n;j++){
    				if(!(((st1>>i)&1)&&((st2>>i)&1)))  continue;
    				if(G[i][j]) r--;
    				else r++;
				}
			ans=max(ans,m+r);
		}
	}
	report(ans);
}
/*
0 1
4 2 2 20
1 2
2 3
*/
