#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int du[n+10]={0},i,cu,cv,j,ansnum,jicnt,vis[n+10]={0},rescnt;
    std::vector<int>edge[n+10];
    int idx=1,head[n+10]={0},nxt[n*n+10],to[n*n+10],opcnt,op[n+10];
    int visedge[n*n]={0};
    for(i=1;i<=m;++i){
    	cu=u[i-1],cv=v[i-1];
    	edge[cu].push_back(cv);
    	edge[cv].push_back(cu);
    	++du[cu],++du[cv];
	}
	jicnt=0,ansnum=n*(n-1)/2;
	for(i=1;i<=n;++i){
		if(((n-1)-du[i])%2==1) ++jicnt;
		rescnt=((n-1)-du[i])-((n-1)-du[i])%2;
		/*memset(vis,0,sizeof(vis));
		for(j=0;j<du[i];++j) vis[edge[i][j]]=1;
		for(j=1;j<=n&&rescnt>0;++j){
			if(!vis[j]){
				resedge[i].push_back(j);
				--rescnt;
			}
		}*/
	}
	ansnum=n*(n-1)/2-jicnt/2;
	report(ansnum);
}
