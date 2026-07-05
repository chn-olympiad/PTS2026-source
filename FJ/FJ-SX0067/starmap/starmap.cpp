#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
int G[510][510];
int ans=0;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
		if(k==2){
			report(n*(n-1)/2);
			return;
		}
        memset(G,0,sizeof(G));
        ans=0;
        int i,j,x,y,l;
        int cnt=m;
        bool f=0;
        for(i=0;i<m;i++){
            x=min(u[i],v[i]),y=max(u[i],v[i]);
            G[x][y]=1;
        }
        for(i=1;i<=k-2;i++){
            for(j=i+1;j<=k-2;j++){
                if(G[i][j]){
                    cnt--;
                }
            }
        }
        ans=(n-k+2)*(n-k+1)/2;
        for(i=1;i<=k-2;i++){
			for(j=k-1;j<=n;j++){
				ans+=G[i][j];
			}
		}
//	printf("%d\n",ans);
        f=(ans-cnt)%2;
            for(j=k-1;j<=n;j++){
                for(l=j+1;l<=n;l++){
                    cnt=0;
                    for(i=1;i<=k-2;i++){
                        cnt+=G[i][j]+G[i][l];
                    }
                    if(2*k-2*cnt-5>0){
                        f=(!f);
                        ans+=2*k-2*cnt-5;
//	printf("%d > %d %d\n",ans,j,l);
						for(i=1;i<=k-2;i++){
							G[i][j]=(!G[i][j]);
							G[i][l]=(!G[i][l]);
							G[j][l]=(!G[j][l]);
						}
                    }
                }
            }
        cnt=0;
        int q=0;
	for(i=1;i<=k-2;i++){
		for(j=i+1;j<=k-2;j++){
			G[i][j]=G[i][j]^f;
			q+=G[i][j];
		}
	}
	ans+=q;
	
	int del=0;
	
	
            for(j=k-1;j<=n;j++){
                for(l=j+1;l<=n;l++){
                    cnt=0;
                    for(i=1;i<=k-2;i++){
                        cnt+=G[i][j]+G[i][l];
                    }
                    cnt=cnt+G[j][l]+q;
					del=max(del,k*(k-1)/2-2*cnt);
                }
            }
    report(ans+del);
}
