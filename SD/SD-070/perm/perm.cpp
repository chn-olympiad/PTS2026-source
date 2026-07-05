#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int N=3e4+10,M=1e2+10;
int C,a[N],us[N],b[M][M],mb[M][M];
int match[N],vis[N];
vector<int>G[N];
int dfs(int u,int x){
	for(int i=0;i<(int)G[u].size();i++){
		int v=G[u][i];
		if(vis[v]==x) continue;
		if(match[v]==-1||((vis[v]=x)&&dfs(match[v],x))){
			match[v]=u;
			return 1;
		}
	}
	return 0;
}
void init(int c, int t){
	C=c;
}
std::vector<int> perm(int n){
	srand(time(0));
	vector<int>ans(n);
	for(int i=0;i<=n;i++){
		a[i]=us[i]=0;
		match[i]=vis[i]=-1;
	}
	if(C<=3){
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				mb[i][j]=1;
			}
			G[i].clear();
		}
		for(int i=0;i<n;i++){
			for(int j=i+1;j<n;j++){
				b[i][j]=query(i,j);
				for(int k=0;k<b[i][j];k++){
					for(int t=0;t<n;t++){
						if(t<i||t>j){
							mb[t][k]=0;
						}
					}
				}
				for(int t=i;t<=j;t++){
					mb[t][b[i][j]]=0;
				}
			}
		}
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				if(mb[i][j]){
					G[i].push_back(j);
				}
			}
		}
		for(int i=0;i<n;i++){
			dfs(i,i);
		}
		for(int i=0;i<n;i++){
			ans[match[i]]=i;
		}
	}
	if(4<=C&&C<=8){
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				mb[i][j]=1;
			}
			G[i].clear();
		}
		int l=0,r=n+1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(l,mid)){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}
		for(int i=0;i<n;i++){
			mb[i][0]=0;
		}
		mb[l][0]=1;
		for(int i=0;i<=l;i++){
			for(int j=l;j<n;j++){
				if(i==j) continue;
				b[i][j]=query(i,j);
				for(int k=0;k<b[i][j];k++){
					for(int t=0;t<n;t++){
						if(t<i||t>j){
							mb[t][k]=0;
						}
					}
				}
				for(int t=i;t<=j;t++){
					mb[t][b[i][j]]=0;
				}
			}
		}
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				if(mb[i][j]){
					G[i].push_back(j);
				}
			}
		}
		for(int i=0;i<n;i++){
			dfs(i,i);
		}
		for(int i=0;i<n;i++){
			ans[match[i]]=i;
		}
	}
	if(C==9||C==10){
		queue<int>q; 
		for(int i=n-2;i>=1;i--){
			a[i]=query(0,i);
		}
		for(int i=n-1;i>=2;i--){
			if(a[i]!=a[i-1]){
				ans[i]=a[i-1];
				us[ans[i]]=1;
			}
		}
		for(int i=1;i<n;i++){
			if(!us[i]) q.push(i);
		}
		for(int i=1;i<n;i++){
			if(!ans[i]){
				ans[i]=q.front();
				q.pop();
			}
		}
	}
	if(C>10){
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				mb[i][j]=1;
			}
			G[i].clear();
		}
		for(int i=0;i<n;i++){
			for(int J=1;J<=2;J++){
				int j=rand()%(n-i)+i;
				b[i][j]=query(i,j);
				for(int k=0;k<b[i][j];k++){
					for(int t=0;t<n;t++){
						if(t<i||t>j){
							mb[t][k]=0;
						}
					}
				}
				for(int t=i;t<=j;t++){
					mb[t][b[i][j]]=0;
				}
			}
		}
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				if(mb[i][j]){
					G[i].push_back(j);
				}
			}
		}
		for(int i=0;i<n;i++){
			dfs(i,i);
		}
		for(int i=0;i<n;i++){
			ans[match[i]]=i;
		}
	}
	return ans;
}
