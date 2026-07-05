#include "starmap.h"
#include <bits/stdc++.h>
int a,b;
void init(int c, int t) {
    a=c,b=t;
	return;
}
int mp[510][510];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    memset(mp,0,sizeof(mp));
    for(int i=0;i<m;i++){
    	int x=u[i],y=v[i];
    	mp[x][y]=mp[y][x]=1;
	}
	int sum=m;
	if(k!=2){
		for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				int cnt=mp[i][j]+mp[j][k]+mp[k][i];
				if(p){
					if(cnt==0){
						sum+=3,p--;
						mp[i][j]=mp[j][k]=mp[k][i]=1;
					} 
					if(cnt==1){
						sum+=1,p--;
						if(mp[i][j]) mp[j][k]=mp[k][i]=1,mp[i][j]=0;
						else if(mp[j][k]) mp[i][j]=mp[k][i]=1,mp[j][k]=0;
						else if(mp[k][i]) mp[i][j]=mp[j][k]=1,mp[k][i]=0;
					} 
				}
			}
		}
		}
	}
	else{
		sum=std::min(n*(n-1)/2-m,p)+m;
	}
    report(sum);
    if(k==2){
    	for(int i=1;i<=n;i++){
    		for(int j=i+1;j<=n;j++){
    			if(mp[i][j]==0&&p){
    				mp[i][j]=mp[j][i]=0;
    				p--;
    				invert(std::vector<int>{i,j});
				}
			}
		}
	}
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

