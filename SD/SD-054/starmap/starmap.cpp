#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;
const int N=505;
int cas;
void init(int c, int t) {
	cas=c;
    return;
}
int mp[N][N];
int cnt;
vector<int>ans[N*N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	memset(mp,0,sizeof mp);
    for(int i=1;i<=cnt;i++)ans[i].clear();
    cnt=0;
	for(int i=0;i<u.size();i++){
		mp[u[i]][v[i]]=1;
		mp[v[i]][u[i]]=1; 
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
    for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
    for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(mp[i][j]+mp[j][k]+mp[i][k]==1){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
    for(int i=1;i<=n;i++){
		for(int j=1+i;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!mp[i][j]&&!mp[j][k]&&!mp[i][k]){
					mp[i][j]^=1;mp[j][i]^=1;
					mp[i][k]^=1;mp[k][i]^=1;
					mp[j][k]^=1;mp[k][j]^=1;
					ans[++cnt].push_back(i);ans[cnt].push_back(j);ans[cnt].push_back(k);
				}
			}
		}
	}
	int tot=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			tot+=mp[i][j];
		}
	}
	report(tot/2);
	for(int i=1;i<=cnt;i++){
		invert(ans[i]);
	} 
}
