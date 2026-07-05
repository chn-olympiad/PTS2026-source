#include "perm.h"
int c,t;
using std::vector
void init(int _c, int _t) {
	c=_c;
	t=_t;
    return;
}
int p[105][105];
int vis[105];
std::vector<int> perm(int n) {
	std::vector<int>ans;
	for(int i=1;i<=n;i++){
		ans.push_back(0);
	}
	if(c<=3){
		vector<int>a[200][2];
		int l[200];
		for(int i=0;i<n;i++){
			l[i]=0;
			ans[i]=-1;
			for(int j=i;j<n;j++){
				q[i][j]=query(i,j);
				a[l][1]=ans[i][0];
				a[l][0].clear();
				if(a[l][1].empty()){
					for(int k=0;k<i;k++){
						a[l][0].push_back(k);
					}
					for(int k=j+1;k<=n;k++){
						a[l][0].push_back(k);
					} 
				}else{
					for(int k:a[l][1]){
						if(k<i||k>j){
							a[l][0].push_back(k);
						}
					}
				}
			}
		}
		for(int i=1;i<=n;i++){
			if(q[1][i]!=q[1][i-1]){
				ans[i]=q[1][i];
				vis[ans[i]]=1;
			}
			if(q[i][n]!=q[i+1][n]){
				ans[i]=q[i][n];
				vis[ans[i]]=1;
 			}
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=a[i][1].size();j++){
				if(ans[a[i][1][j]]!=-1){
					a[i][1].erase(j);
				}
			}
		}
		for(int i=0;i<n;i++){
			l[i]=a[l][0].size();
			if(l[i]==1){
				q.push_back(l[i]);
			}
		}
	}else if(c<=8){
	}else if(c<=10){
	}else if(c<=12){
		int k=n;
		for(int i=0;i<n-1;i++){
			ans[i]=query(i+1,n-1);
			if(i!=0&&ans[i]==ans[i-1]){
				k=i-1;
				break;
			}
		}
		for(int i=n-1;i>k;i--){
			ans[i]=query(0,i-1);
		}
		return ans;
	}else if(c<=14){
	}else{
	}
}
/*
12 3
4
3 2 1 0
4
0 1 2 3
10
9 7 5 3 1 0 2 4 6 8
*/

