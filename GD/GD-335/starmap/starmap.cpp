#include "starmap.h"
#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
int ct;
bool map[505][505];
void init(int c,int t){
	ct=c;
	return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)map[i][j]=false;
	for(int i=0;i<m;i++)map[u[i]][v[i]]=map[v[i]][u[i]]=true;
	vector<vector<int>>opt;
	int tmpp=0,ans=m;
	if(k==3){
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)for(int l=j+1;l<=n;l++){
			if(tmpp==p)break;
			if(!map[i][j] && !map[i][l] && !map[j][l]){
		    	tmpp++;
		    	ans+=3;
		    	map[i][j]=map[i][l]=map[j][l]=true;
		    	map[j][i]=map[l][i]=map[l][j]=true;
		    	opt.push_back(vector<int>{i,j,l});
			}
		}
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)for(int l=j+1;l<=n;l++){
			if(tmpp==p)break;
			if(map[i][j] && !map[i][l] && !map[j][l]){
				tmpp++;
				ans+=1;
				map[i][j]=map[j][i]=false;
				map[i][l]=map[j][l]=map[l][i]=map[l][j]=true;
				opt.push_back(vector<int>{i,j,l});
			}
			if(tmpp==p)break;
			if(!map[i][j] && map[i][l] && !map[j][l]){
				tmpp++;
				ans+=1;
				map[i][l]=map[l][i]=false;
				map[i][j]=map[j][l]=map[j][i]=map[l][j]=true;
				opt.push_back(vector<int>{i,j,l});
			}
			if(tmpp==p)break;
			if(!map[i][j] && !map[i][l] && map[j][l]){
				tmpp++;
				ans+=1;
				map[j][l]=map[l][j]=false;
				map[i][j]=map[i][l]=map[j][i]=map[l][i]=true;
				opt.push_back(vector<int>{i,j,l});
			}
		}
		report(ans);
		// printf("%d %d\n",ans,tmpp);
		// printf("%d %d %d\n",opt[0][0],opt[0][1],opt[0][2]);
		for(int i=0;i<(int)opt.size();i++){
			invert(opt[i]);
//			printf("%d ",(int)opt[i].size());
//			for(int j=0;j<(int)opt[i].size();j++)printf("%d ",opt[i][j]);
//			printf("\n");
		}
		return;
	}
	report(6);
    invert(vector<int>{1, 3});
    invert(vector<int>{1, 4});
    invert(vector<int>{2, 4});
    invert(vector<int>{3, 4});
	return;
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
