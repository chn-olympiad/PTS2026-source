#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=6e4+5;
inline void init(int c,int t){
	return;
}
vector<int> ans;
int pos[N],idx[N],num[N],cnt;
inline vector<int> perm(int n){
	memset(cnt,0,sizeof(cnt));
	memset(num,0,sizeof(num));
	memset(idx,0,sizeof(idx));
	cnt=0;
	ans.clear();
	if(n==2){
		int  k=query(0,0);
		if(k==1){
			ans.push_back(0);
			ans.push_back(1);
		}  
		else{
			ans.push_back(1);
			ans.push_back(0);
		}
		return ans;
	}
	if(!query(1,n-1)){
		ans.push_back(0);
		int last=1;
		for(int i=1;i<n;i++){
			ans.push_back(i);
			pos[i]=i;
			int k=query(1,i);
			if(k!=last){
				idx[++cnt]=i;
				num[cnt]=last;
				last=k;
			}
		} 
		for(int i=1;i<=cnt;i++){
			swap(ans[pos[num[i]]],ans[idx[i]]);
			pos[num[i]]=idx[i];
		}
		return ans;
	}
	else{
		int last=-1,id=0,los=0;
		for(int i=0;i<n-1;i++){
			int k=query(i+1,n-1);
			if(k!=last){
				if(!k) los=i;
				ans.push_back(k);
				last=k;
				pos[k]=id++;
				num[k]=1;	
			}
			else{
				bool ok=false;
				for(int i=k+1;i<n && !ok;i++){
					if(!num[i]){
						ans.push_back(i);
						num[i]=1;
						pos[i]=id++;
						ok=true; 
					}
				}
			}
		}
		for(int i=n-1;i>los;i--){
			int d=query(1,i-1);
			if(d!=ans[i]) swap(ans[pos[d]],ans[i]);
		}
		return ans;
	}
}
