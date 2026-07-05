#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int a[25][25];
vector<int>vec;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    	vec.clear();
    for(int i=1;i<=n;i++){
    	for(int j=1;j<=n;j++){
    		a[i][j]=0;
		}
	}
	for(int i=1;i<=m;i++){
		a[u[i-1]][v[i-1]]=1;
		a[v[i-1]][u[i-1]]=1;
	}
	while(1){
		int ck=0;
		for(int i=0;i<(1<<n);i++){
			int cnt=0;
			for(int j=0;j<n;j++){
				if(i&(1<<j))cnt++;
			}
			if(cnt==k){
				int cnt1=0;
				for(int j=0;j<n;j++){
					for(int k=j+1;k<n;k++){
						if((i&(1<<j))&&(i&(1<<k))){
							if(a[j+1][k+1])cnt1++;
						}
						}
					}
					if(cnt1*2<k*(k-1)/2){
						for(int j=0;j<n;j++){
							for(int k=j+1;k<n;k++){
								if((i&(1<<j))&&(i&(1<<k))){
									if(a[j+1][k+1])a[j+1][k+1]=0;
									else a[j+1][k+1]=1;
								}
							}
						}
						vec.push_back(i);
						ck=1;//break;
					}
				}
				//if(ck==1)break;
			}
			if(ck==0)break;
		}
		long long ans=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(a[i][j]){
				//	cout<<i<<" "<<j<<endl;
					ans++;
				}
			}
		}
		report(ans);
//		cerr<<vec.size()<<endl;
		if(vec.size()<=p){
			vector<int>vec1;vec1.clear();
			for(auto t:vec){
				vec1.clear(); 
				for(int j=0;j<n;j++){
					if((1<<j)&t)vec1.push_back(j+1);
				}
				invert(vec1);
			}
		}
}
