#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=5009;
int cc,nn,a[N],ok[N][N],h[N];
vector<int> ans;
void init(int c, int t) {
	cc=c;
    return;
}
bool check(){
	bool flag=1;
	for(int i=1;i<=nn;i++){
		for(int j=i;j<=nn;j++){
			for(int k=0;k<=nn-1;k++) h[k]=0;
			for(int k=i;k<=j;k++) h[a[k]]=1;
			int idd=nn;
			for(int k=0;k<=nn;k++){
				if(h[k]==0){
					idd=k;
					break;
				}
			}
			if(ok[i][j]!=idd) flag=0;
		}
	}
	return flag;
}
std::vector<int> perm(int n) {
	nn=n;
	ans.clear();
	if(cc==11||cc==12){
		int iddd;
		for(int i=1;i<=n;i++){
			int res=query(i-1,i-1);
			if(res==1){
				iddd=i;
				a[i]=0;
				break;
			}
		}
		int l=iddd,r=iddd;
		for(int i=1;i<=n-1;i++){
			if(l==1){
				a[++r]=i;
				continue;
			}
			if(r==nn){
				a[--l]=i;
				continue;
			}
			int res=query(l-1-1,r-1);
			if(res==i+1){
				a[l-1]=i;
				l--;
			}
			else{
				a[r+1]=i;
				r++;
			}
		}
		for(int i=1;i<=n;i++) ans.push_back(a[i]);
		return ans;
	}
	for(int i=1;i<=n;i++)
		for(int j=i;j<=n;j++){
			ok[i][j]=query(i-1,j-1);
		}
	for(int i=1;i<=n;i++) a[i]=i-1;
	while(next_permutation(a+1,a+n+1)){
		if(check()){
			for(int i=1;i<=n;i++) ans.push_back(a[i]);
			break;
		}
	}
    return ans;
}
