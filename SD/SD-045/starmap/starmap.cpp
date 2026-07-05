#include "starmap.h"
int Rc;
void init(int c, int t) {
	Rc=c;
    return;
}
int e[550][550],deg[550];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int ans1=0;
    for(int i=0;i<m;i++){
//    	deg[u[i]]++;
//    	deg[v[i]]++;
    	e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(i==j) continue;
			e[i][j]^=1;
			deg[i]+=e[i][j]; 
		}
	}
	for(int i=1;i<=n;i++){
		ans1=ans1+(deg[i]&1);
	}
	ans1=(n-1)*n/2-ans1/2;
	report(ans1);
    for(int i=1;i<=n;i++){
    	int x=-1,y=-1;
    	for(int j=1;j<=n;j++){
    		if(e[i][j]==1){
    			if(x==-1) x=j;
    			else y=j;
			}
			if(x!=-1&&y!=-1){
    			std::vector<int>vec;
				vec.push_back(i);
				vec.push_back(x);
				vec.push_back(y);
				invert(vec);
				e[i][x]^=1;e[x][i]^=1;
				e[i][y]^=1;e[y][i]^=1;
				e[x][y]^=1;e[y][x]^=1;
				x=y=-1;
			}
		}
	}
    
    for(int i=1;i<=n;i++){
    	deg[i]=0;
    	for(int j=1;j<=n;j++){
    		e[i][j]=0;
		}
	}
}
