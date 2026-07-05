#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	int k=1;
	int a[15],v1[15],v2[15],v3[15],z,b[i];
	memset(a,0,sizeof(a));
	memset(v1,0,sizeof(v1));
	memset(v2,0,sizeof(v2));
	memset(v3,0,sizeof(v3));
	while(k++){
		if(k==n) break;
		for(int i=0;i<n;i++){
			if(i+k<n){
				z=query(i,i+k);
				if(k==1&&z!=0){
					a[i]=0;
					v1[i]=1;
				}
				else if(k>1){
					int d=0;
					for(int j=i;j<=i+k;j++){
						b[j]=a[j];
						if(v1[j]==0) d++;
					}
					sort(b+i,b+j+k);
					int s=0;
					for(int j=i;j<=i+k;j++){
						if(b[j]==s) s++;
					}
					if(s>z){
						for(int j=i;j<=i+k;j++){
							if(v1[j]==2&&a[j]>=z){
								for(int o=v2[j];o<=v3[j];o++){
									if(v[o]==2&&a[o]<z){
										int tw=a[o];
										a[o]=a[j]
										a[j]=tw;
										v2[j]=i;
										v3[j]=i+k;
									}
								}
							}
						}
					}
					else if(s==z){
						for(int j=i;j<=i+k;j++){
							if(v1[j]==0){
								a[j]=666;
								v[j]=2;
							}
						}
					}
					else if(s+d>=z){
						for(int j=i;j<=i+k;j++){
							if(v1[j]==0&&s<=z){
								a[j]=s;
								v1[j]=2;
								s++;
								v2[j]=i;
								v3[j]=i+k;
							}
						}

					}
					else if(s+d<z){
						for(int j=i;j<=i+k;j++){
							if(v1[j]==0&&s<=z){
								a[j]=s;
								v1[j]=2;
								s++;
								v2[j]=i;
								v3[j]=i+k;
							}
							else if(v1[j]==2){
								if(a[j]==666){
                                    a[j]=s;
								    v1[j]=2;
								    s++;
								    v2[j]=i;
								    v3[j]=i+k;
								}
								else if(a[j]<s-1){
                                    for(int o=v2[j];o<=v3[j];o++){
									    if(v[o]==2&&a[o]>=s&&a[o]<z){
										    int tw=a[o];
									    	a[o]=a[j]
								    		a[j]=tw;
								    		v2[j]=i;
								    		v3[j]=i+k;
								    	}
							    	}
								}
							}
						}
					}
				}
			}
		}
	}
	return std::vector<int>{a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9]};
}