#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+10;
int sid,a[maxn],L,R,vis[maxn],st[maxn],tp,val,op[maxn];
vector<int>ans;
int query(int l,int r);
void init(int c,int t){
	sid=c;
	return;
}
std::vector<int>perm(int n){
	for(int i=0;i<n;i++){
		vis[i]=0;
		op[i]=0;
	}
	if(sid==9||sid==10){
		vis[0]=1;
		a[0]=0;
		L=R=0;
	}
	else{
		int l=0,r=n-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(l,mid)){
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
		a[l]=0;
		vis[0]=1;
		L=R=l;
	}
	for(int i=1;i<n;i++){
		if(vis[i]){
			continue;
		}
		if(L==0&&!op[i]){
			for(int j=i;j<n;j++){
				op[j]=2;
			}
		}
		if(R==n-1&&!op[i]){
			for(int j=i;j<n;j++){
				op[j]=1;
			}
		}
		if(!op[i]){
			val=query(0,R);
			for(int j=i;j<val;j++){
				op[j]=1;
			}
			op[val]=2;
		}
		if(op[i]==1){
			while(L>0){
				L--;
				st[++tp]=L;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
		else{
			while(R<n){
				R++;
				st[++tp]=R;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
	}
	vector<int>().swap(ans);
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
