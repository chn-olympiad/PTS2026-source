#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int a[N],vis[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	memset(vis,0,sizeof vis);
	int l=0,r=0;
    for(int i=1;i<=n;i++){
    	if(query(i,i)==1) l=i,r=i,vis[i]=1;
	}
	for(int i=1;i<n;i++){
		int f=0;
		for(int j=l-1;j>=1;j--){
			int op=query(j,r);
			if(op>=i+1){
				a[j]=i;
				vis[j]=1;
				int oo=op;
				op--;
				for(int k=j+1;op>i;k++){
					if(!vis[k]){
						vis[k]=1;
						a[k]=op;
						op--;
					}
				}
				f=1;
				l=j;
				i=oo-1;
				break;
			}
		}
		if(f) continue;
		for(int j=r+1;j<=n;j++){
			int op=query(l,j);
			if(op>=i+1){
				a[j]=i;
				vis[j]=1;
				int oo=op;
				op--;
				for(int k=j-1;op>i;k--){
					if(!vis[k]){
						vis[k]=1;
						a[k]=op;
						op--;
					}
				}
				r=j;
				i=oo-1;
				break;
			}
		}
	}
	std::vector<int> ans;
	for(int i=1;i<=n;i++) ans.push_back(a[i]);
    return ans;
}
int main(){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	return 0;
}
