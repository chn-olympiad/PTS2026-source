#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int pic[20][20];
vector<int> tmp;
vector<vector<int> > chs,ans;
void dfs(int i,int num,int k,int n){
	if(num==k+1){
		chs.push_back(tmp);
		return;
	}
	tmp.push_back(i);
	for(int j=i+1;j<=n+1;j++){
		dfs(j,num+1,k,n);
	}
	tmp.pop_back();
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    memset(pic,0,sizeof pic);
    ans.clear();
    chs.clear();
    for(int i=0;i<m;i++)pic[u[i]][v[i]]=pic[v[i]][u[i]]=1;
    tmp.clear();
    for(int i=1;i<=n;i++)dfs(i,1,k,n);
//    for(auto c:chs){
//    	printf("Chs:");
//    	for(auto i:c)printf("%d ",i);
//    	puts("");
//	}
    while(1){
    	bool flag=0;
		vector<int> op;
    	for(auto c:chs){
    		int cnt[2]={0,0};
    		for(auto u1:c){
    			for(auto v1:c){
    				if(u1==v1)continue;
    				cnt[pic[u1][v1]]++;
				}
			}
			cnt[0]/=2;cnt[1]/=2;
			if(cnt[0]>cnt[1]){
				flag=1;
				op=c;
				break;
			}
		}
		if(!flag)break;
		for(auto u1:op){
    		for(auto v1:op){
    			if(u1==v1)continue;
    			pic[u1][v1]^=1;
			}
		}
		ans.push_back(op);
	}
	int sum=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(i==j)continue;
			if(pic[i][j])sum++;
		}
	}
	report(sum/2);
	for(auto a:ans)invert(a);
}