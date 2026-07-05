#include "starmap.h"
# include<queue>
# include<unordered_map>
# include<cstdio>
# include<cstring>
int bh[30][30],val[48630],ans,max_ans;
std::unordered_map<int,int>Z,bz;
std::vector<int>choose[48630];
int N,VAL,eges;

void DFS(int V){
	if(Z[V])DFS(V^val[Z[V]]),invert(choose[Z[V]]);
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	//´óÇå¿Õ 
	N=VAL=eges=0,max_ans=-1,ans=0;
	std::memset(bh,0,sizeof(bh)),std::memset(val,0,sizeof(val)),
	Z.clear(),bz.clear();
	for(int i = 0;i<48630;i++)choose[i].clear();
	
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)bh[i][j]=bh[j][i]=1<<(N++),eges++;
	for(int i = 0;i<m;i++)VAL^=bh[u[i]][v[i]];
	N=0;
	for(int i = 0;i<(1<<n);i++){
		int z=0;
		for(int j=0;j<n;j++)if(i>>j&1)z++;
		if(z!=k)continue;
		++N,val[N]=0,choose[N].clear();
		for(int j=0;j<n;j++)if(i>>j&1)choose[N].push_back(j+1);
		for(int j = 0;j<k;j++)for(int l = j+1;l<k;l++)
		val[N]|=bh[choose[N][j]][choose[N][l]];
	}
	std::queue<int>Q;
	Q.push(VAL);
	Z[VAL]=0,bz[VAL]=1;
	while(!Q.empty()){
		int a=Q.front();
		Q.pop();
		int V=0;
		for(int i = 0;i<eges;i++)if(a>>i&1)V++;
		if(V>max_ans)max_ans=V,ans=a;
		for(int i = 1;i<=N;i++)if(!bz[a^val[i]]){
			int to=a^val[i];
			Z[to]=i,bz[to]=1;
			Q.push(to);
		}
	}
	report(max_ans);
	DFS(ans);
}//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
