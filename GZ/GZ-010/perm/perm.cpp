#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	vector<int>ans(n);

	int queryans[15][15],vis[15];
	if(n<=10){
		for(int i=0;i<=n+2;i++)for(int j=0;j<=n+2;j++)queryans[i][j]=-1;
		for(int i=1;i<=n;i++)vis[i]=0; 
		for(int l=1;l<=n;l++){
			for(int r=l;r<=n;r++){
				queryans[l][r]=query(l-1,r-1);
			}
		}for(int i=0;i<=n+2;i++)queryans[i][n+1]=queryans[i][n],queryans[i][n+2]=queryans[i][n],queryans[0][i]=queryans[1][i];
		int dectionofzero=1;
		if(queryans[2][n]==0)dectionofzero=1;
		else for(;dectionofzero<=n;dectionofzero++)if(queryans[1][dectionofzero-1]==0&&queryans[dectionofzero+1][n]==0)break;
		int lstl=dectionofzero,lstr=dectionofzero;
		vis[dectionofzero]=1;ans[dectionofzero-1]=0;
		for(int i=1;i<n;i++){
			int right=queryans[lstl][n],left=queryans[1][lstr],mid=queryans[lstl][lstr];
//			printf("%d %d %d %d %d\n",lstl,lstr,left,mid,right);
			if(mid>i){
				for(int j=lstl;j<=lstr;j++){
					if(!vis[j]){
						vis[j]=1;
						ans[j-1]=i;
//					printf("%d ",j);
						break;
					}
				}
			}else if(left>i){
				while(queryans[lstl][lstr]<=i)lstl--;
				vis[lstl]=1;
				ans[lstl-1]=i;
//				printf("%d ",lstl);
			}else if(right>i){
				while(queryans[lstl][lstr]<=i)lstr++;
				vis[lstr]=1;
				ans[lstr-1]=i;
//				printf("%d ",lstr);
			}
//			printf("\n");
		}return ans;
	}
	
	
	deque<int>inmidweixuan; 
	int dectionofzero=1,L=1,R=n;
	while(L<=R){
		int mid=(L+R)/2;
		if(query(1-1,mid-1)>0){
			R=mid-1;
			dectionofzero=mid;
		}else{
			L=mid+1;
		}
	}
	int lstl=dectionofzero,lstr=dectionofzero;
	ans[dectionofzero-1]=0;
	for(int i=1;i<n;i++){
//		printf("%d %d %d %d %d %d\n",i,lstl,lstr,query(1-1,lstr-1),query(lstl-1,lstr-1),query(lstl-1,n-1));
		if(query(lstl-1,lstr-1)>i){
//			for(int j=lstl;j<=lstr;j++){
//				if(!vis[j]){
//					vis[j]=1;
//					ans[j-1]=i;
////					printf("%d ",j);
//					break;
//				}
//			}
			int j=inmidweixuan.front();
			inmidweixuan.pop_front();
			ans[j-1]=i;
//			printf("%d ",j);
		}else if(query(1-1,lstr-1)>i){
			int L=1,R=lstl-1,vectordection=0;
			while(L<=R){
				int mid=(L+R)/2;
				if(query(mid-1,lstr-1)>i){
					L=mid+1;
					vectordection=mid;
				}else{
					R=mid-1;
				}
			}
			ans[vectordection-1]=i;
			for(int i=vectordection+1;i<lstl;i++)inmidweixuan.push_front(i);
			lstl=vectordection;
//			printf("%d ",vectordection);
		}else if(query(lstl-1,n-1)>i){
			int L=lstr+1,R=n,vectordection=0;
//				printf("%d %d\n",L,R);
			while(L<=R){
				int mid=(L+R)/2;
				if(query(lstl-1,mid-1)>i){
					R=mid-1;
					vectordection=mid;
				}else{
					L=mid+1;
				}
			}
			ans[vectordection-1]=i;
			for(int i=lstr+1;i<vectordection;i++)inmidweixuan.push_back(i);
			lstr=vectordection;
//			printf("%d ",vectordection);
		}
//		printf("\n");
	}return ans;
}

