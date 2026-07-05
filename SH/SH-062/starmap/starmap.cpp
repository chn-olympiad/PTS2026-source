#include "starmap.h"

void init(int c, int t) {
    return;
}
#define N 555
bool b[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	if(k==2){
		for(int i=0;i<m;i++)b[u[i]][v[i]]=1,b[v[i]][u[i]]=1;
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!b[i][j])invert(std::vector<int>{i,j});
	}
	else report(n*(n-1)/2);
}
