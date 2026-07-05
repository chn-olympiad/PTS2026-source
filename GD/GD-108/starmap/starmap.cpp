#include "starmap.h"

const int N=5e2+5;
int n;
int bz[N][N];
int tot=0;
int a1[N*N],a2[N*N],a3[N*N];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1; i<=n; i++){
        for(int j=i+1; j<=n; j++){
            bz[i][j]=0;
        }
    }
	for(int i=0; i<u.size(); i++){
		bz[u[i]][v[i]]=1;
	}
    tot=0;
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1; i<=n; i++){
			for(int j=i+1; j<=n; j++){
				if(bz[i][j]==0){
					invert(std::vector<int>{i,j});
				}
			}
		}
		return;
	}
    for(int i=1; i<n; i++){
        for(int j=i+1; j<n; j++){
            if(bz[i][j]==0){
                tot++;
                a1[tot]=i;
                a2[tot]=j;
                a3[tot]=n;
                bz[i][j]^=1;
                bz[i][n]^=1;
                bz[j][n]^=1;
            }
        }
    }
    for(int i=1; i<n; i++){
        for(int j=i+1; j<n; j++){
            if(bz[i][n]==0&&bz[j][n]==0){
                tot++;
                a1[tot]=i;
                a2[tot]=j;
                a3[tot]=n;
                bz[i][n]^=1;
                bz[j][n]^=1;
                bz[i][j]^=1;
            }
        }
    }
    int Ans=0;
    for(int i=1; i<=n; i++){
        for(int j=i+1; j<=n; j++){
            Ans+=bz[i][j];
        }
    }
    report(Ans);
    for(int i=1; i<=tot; i++){
        invert(std::vector<int>{a1[i],a2[i],a3[i]});
    }
    return;
}

