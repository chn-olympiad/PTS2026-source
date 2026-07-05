#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
void init(int c,int t){
	C=c,T=t;
	return;
}
vector<int> perm(int n){
	if(C>=1&C<=3){
		int f[15][15]={0};
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++)f[i][j]=query(i-1,j-1);
		}
		int a[15]={0};
		for(int i=1;i<=n;i++)a[i]=i-1;
		do{
			int f2[15][15]={0};
			for(int i=1;i<=n;i++){
				int tong[15]={0};
				for(int j=i;j<=n;j++){
					tong[a[j]]=1;
					for(int k=0;k<=n;k++){
						if(!tong[k]){
							f2[i][j]=k;
							break;
						}
					}
				}
			}
			int fl=1;
			for(int i=1;i<=n;i++){
				for(int j=i;j<=n;j++){
					if(f2[i][j]!=f[i][j]){
						fl=0;
						break;
					}
				}
			}
			if(fl){
				vector<int> ans;
				for(int i=1;i<=n;i++)ans.push_back(a[i]);
				return ans;
			}
		}while(next_permutation(a+1,a+n+1));
	}
	else if(C>=4&&C<=8){
		int tp=-1;
		for(int i=1;i<=n;i++)if(query(i-1,i-1)==1)tp=i;
		int f[105][105]={0};
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				if(j<tp||i>tp)continue;
				f[i][j]=query(i-1,j-1);
			}
		}
		int t2[105]={0};
		vector<int> ans;
		for(int i=1;i<=n;i++){
			int tong[105]={0};
			for(int j=1;j<=i;j++){
				for(int k=i;k<=n;k++)tong[f[j][k]]=1;
			}
			int maxx=0;
			maxx=max(f[1][i-1],f[i+1][n]);
			for(int k=maxx;k<n;k++){
				if(!tong[k]&&!t2[k]){
					ans.push_back(k);
					t2[k]=1;
					break;
				}
			}
		}
		return ans;
	}
	else if(C>=9&&C<=10){
		vector<int> ans;
		ans.push_back(0);
		int tong[30005]={0};
		tong[0]=1;
		int las=1;
		for(int i=2;i<=n;i++){
			int tp=query(0,i-1);
			for(int k=las;k<n;k++){
				if(!tong[k]&&k!=tp){
					ans.push_back(k);
					tong[k]=1;
					break;
				}
			}
			las=tp;
		}
	}
}
