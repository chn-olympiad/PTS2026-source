#include "starmap.h"

void init(int c,int T){
	return ;
}
const int N=503;
bool b[N][N];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){
		report(n*(n-1)/2);
		for(int i=0;i<u.size();i++){
			int x=std::min(u[i],v[i]),y=std::max(u[i],v[i]);
			b[x][y]=true;
		}
		for(int i=1;i<n;i++){
			for(int j=i+1;j<=n;j++){
				if(!b[i][j])invert(std::vector<int>{i,j});
			}
		}
		return ;
	}
	int s=n*(n-1)/2,t=k*(k-1)/2;
	std::vector<int> ans(k);
	report((m+t*p)%s);
	for(int i=0;i<k;i++)ans[i]=i;
	invert(ans);
}
