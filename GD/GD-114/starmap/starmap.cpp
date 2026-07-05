#include "starmap.h"
const int N=505;
int ID,T,mp[N][N]; 
void init(int c, int t) {
	ID=c,T=t;
    return;
}
struct node{
	int x,y,z;
};
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	for (int i=1;i<=n;i++) 
		for (int j=1;j<=n;j++) mp[i][j]=0;
   	for (int i=0;i<m;i++)
   		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	if (k==2){
		report(n*(n-1)/2);
   		for (int i=1;i<=n;i++)
   			for (int j=i+1;j<=n;j++)	
   				if (!mp[i][j]) invert(std::vector<int>{i,j});
	}
	else if (k==3){
		int res=m,tot=0;
		std::vector<node> ans;
		ans.clear();
		bool ok=1;
		while (ok){
			ok=0;
			for (int i=1;i<=n;i++)
				for (int j=i+1;j<=n;j++)
					for (int w=j+1;w<=n;w++)
						if (mp[i][j]+mp[i][w]+mp[j][w]==0&&tot<p){
							res+=3; ok=1;
							mp[j][i]^=1,mp[w][i]^=1,mp[w][j]^=1;
							mp[i][j]^=1,mp[i][w]^=1,mp[j][w]^=1;
							ans.push_back({i,j,w});
							tot++; 
						}
			for (int i=1;i<=n;i++)
				for (int j=i+1;j<=n;j++)
					for (int w=j+1;w<=n;w++)
						if (mp[i][j]+mp[i][w]+mp[j][w]==1&&tot<p){
							res++; ok=1;
							mp[j][i]^=1,mp[w][i]^=1,mp[w][j]^=1;
							mp[i][j]^=1,mp[i][w]^=1,mp[j][w]^=1;
							ans.push_back({i,j,w});
							tot++; 
						}
		}
		report(res);
		for (int i=0;i<(int)ans.size();i++) invert(std::vector<int>{ans[i].x,ans[i].y,ans[i].z});
	}else report(n*(n-1)/2-2*(n%k));
}
/*
0 1
4 1 3 200
1 2



*/
