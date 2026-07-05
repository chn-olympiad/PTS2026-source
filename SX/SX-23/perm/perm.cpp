#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::mt19937 rd(time(0));
	int a[15][15];
	int mct=0;
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			a[i][j]=a[j][i]=query(i,j);
		}
	}
	bool vis[15];
	bool ue[15];
	std::vector<int> v;
	int bg=rd()%n;
	bool mk;
	for(int k=0;k<=2*n;k++){
		++mct;
	mct%=n;
	std::vector<int> fn;
	mk=0;
	bg=rd()%n;

	for(int j=0;j<n;j++) ue[j]=0;

		for(int i=0;i<n;i++){

			mk=0;
			bg=rd()%n;
			for(int j=i;j<n;j++){
				vis[a[i][j]]=1;
			}
			if(bg&1){
				bg=rd()%n;
				if((rd()%n*2+1)&1){
					bg=mct;
				}
				if(bg&1) bg=(n>>1);
				for(int j=0;j<bg;j++){
					if(vis[j]||ue[j]) continue;
					else {
						fn.push_back(j);
						ue[j]=1;
						mk=1;
						break;
					}
				}
				if(!mk){


				for(int j=n-1;j>=bg;j--){
					if(vis[j]||ue[j]) continue;
					else {
						fn.push_back(j);
						ue[j]=1;
						break;
					}
				}
				}
			}else{
				bg=rd()%n;
				if((rd()%n*2+1)&1){
					bg=mct;
				}
				if(bg&1) bg=(n>>1);
				for(int j=bg;j<n;j++){
					if(vis[j]||ue[j]) continue;
					else {
						fn.push_back(j);
						ue[j]=1;
						mk=1;
						break;
					}
				}
				if(!mk){


				for(int j=0;j<bg;j++){
					if(vis[j]||ue[j]) continue;
					else {
						fn.push_back(j);
						ue[j]=1;
						break;
					}
				}
				}
			}

			for(int j=i;j<n;j++){
				vis[a[i][j]]=0;
			}
		}
		bool fp=1;
		if(fn.size()<n) continue;
		for(int d=0;d<n;d++){
			for(int ur=d;ur<n;ur++){
				std::vector<int> mexw(n+2);
				for(int G=d;G<=ur;G++) mexw[fn[G]]=1;
				for(int G=0;G<n;G++){
					if(!mexw[G]){
						if(G!=a[d][ur]) {
							fp=0;
							break;
						}
						else{
							for(int ED:fn) v.push_back(ED);
							return v;

						}
					}
				}
				if(!fp) continue;
				if(n!=a[d][ur]) continue;
				for(int ED:fn) v.push_back(ED);
				return v;

			}
		}


	}
    return v;
}
