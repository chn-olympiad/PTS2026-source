#include <bits/stdc++.h>
#include <vector>
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	bool b[30010][30010]={0};
	int ans[30010];
	for(int i=0;i<n;i++) ans[i]=-1;
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			int q=query(i,j);
			for(int k=i;k<=j;k++){
				b[k][q]=1;
			}
		}
	}
	int tl=n;
	while(tl--){
		for(int i=0;i<n;i++){
			int cl=0,clnm;
			for(int j=0;j<n;j++){
				if(b[i][j]==0) cl++,clnm=j;
			}
			if(cl==1){
				ans[i]=clnm;
				for(int k=0;k<n;k++){
					b[i][k]=1;
				}
			}
		}
		for(int i=0;i<n;i++){
			int cl=0,clnm;
			for(int j=0;j<n;j++){
				if(b[j][i]==0) cl++,clnm=j;
			}
			if(cl==1){
				ans[clnm]=i;
				for(int k=0;k<n;k++){
					b[k][clnm]=1;
				}
			}
		}
	}
	for(int i=0;i<n;i++){
		if(ans[i]!=-1) continue;
		for(int j=0;j<n;j++){
			if(b[i][j]==0){
				ans[i]=j;
				for(int k=0;k<n;k++){
					b[i][k]=1;
				}
				break;
			}
		}
	}
	std::vector<int> a;
	for(int i=0;i<n;i++){
		a.push_back(ans[i]);
	}
    return a;
}
/*
    \     ____     /    ___                                                                       
  ____   |    |   / /  |   |     |      |         _________     | 
     /   |————|    /   /   \     |    __|____    |              |   
    /    |____|   /|  /     \    | \    |   |    |    |         |  
   ——/   |\        |   _____   / |  ____|___|__  |____|____     |   
    /    | \/      |   \   /     |      /\            |         |   
   /     |/ \_     |    \_/      |     /  \        /  | \        
  /_____________   |    / \      |    /    \         \|         。   
                                                                                                             
*/
