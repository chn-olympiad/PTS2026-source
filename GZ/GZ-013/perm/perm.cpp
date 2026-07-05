#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
using ll=long long;
constexpr int N=3e4+10;
ll cw;
bool f2[15],flag,f[N];
ll xx[15],idx;
vector<int> w(N);
ll cha[105][105];
void init(int c,int t){
	cw=c;
	return;
}
void dfs(int k,int n){
	if(k==n-1){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				memset(f2,0,sizeof(f2));
				for(int k=i;k<=j;k++){
					f2[w[k]]=1;
				}
				for(int k=0;k<n;k++){
					if(f2[k]==1&&cha[i][j]==k) return;
					if(f2[k]==0&&cha[i][j]!=k) return;
					if(f2[k]==0&&cha[i][j]==k) break;
				}
			}
		}
		flag=1;
		return;
	}
	if(flag) return;
	for(int i=idx;i>=1;i--){
		if(flag) return;
		if(f[xx[i]]) continue;
		w[k]=xx[i];
		f[xx[i]]=1;
		dfs(k+1,n);
		if(flag) return;
		f[xx[i]]=0;
		w[k]=-1;
	}
	return;
}
vector<int> perm(int n){
	vector<int> ans;
	ans.clear();
	for(int i=0;i<n;i++) w[i]=-1;
	if(cw==11||cw==12||cw==0){
		int l=1,r=n-2;
		while(1){
			if(l==n){
				w[l-1]=0;
				for(int i=0;i<n;i++){
					ans.push_back(w[i]);
				}
				return ans;
			}
			int z=query(l,n-1);
			if(z==0){
				w[l-1]=0;
				r=l-1;
				break;
			}
			w[l-1]=z;
			l++;
		}
		while(r<n-1){
			w[r+1]=query(0,r);
			r++;
		}
		for(int i=0;i<n;i++){
			ans.push_back(w[i]);
		}
		return ans;
	}else if(cw<=3){
		flag=0;
		idx=0;
		memset(f,0,sizeof(f));
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				cha[i][j]=query(i,j);
			}
		}
		w[0]=cha[1][n-1];
		w[n-1]=cha[0][n-2];
		f[w[0]]=1;
		f[w[n-1]]=1;
		for(int i=0;i<n;i++){
			if(f[i]) continue;
			xx[++idx]=i;
		}
		dfs(1,n);
		for(int i=0;i<n;i++) ans.push_back(w[i]);
		return ans;
	}else{
		flag=0;
		idx=0;
		memset(f,0,sizeof(f));
		for(int i=0;i<n;i++){
			for(int j=i+1;j<n;j++){
				cha[i][j]=query(i,j);
			}
		}
		w[0]=cha[1][n-1];
		w[n-1]=cha[0][n-2];
		f[w[0]]=1;
		f[w[n-1]]=1;
		for(int i=0;i<n;i++){
			if(f[i]) continue;
			xx[++idx]=i;
		}
		dfs(1,n);
		for(int i=0;i<n;i++) ans.push_back(w[i]);
		return ans;
	}
}
