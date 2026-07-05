#include"starmap.h"
using namespace std;
void init(int c,int t){
	return ;
}
const int N=510;
bool e[N][N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	report(n*(n-1)/2);
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
		e[i][j]=0;
	for(int i=0;i<m;++i)
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	if(k==2)for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(i!=j&&!e[i][j])
		invert(vector<int>{i,j}),e[i][j]=e[j][i]=1;
}