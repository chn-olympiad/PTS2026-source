#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
const int N=3e4+10;
void init(int c, int t){
    return ;
}
std::vector<int> perm(int n) {
	int a[n+10],v[n+10];
	vector<int> ans;
	queue<int> q;
	for(int i=0;i<=n;i++){
		a[i]=-1;
		v[i]=0;
	}
	int l=1,r=n-2;
	while(r>=0){
		int x=query(0,r);
		if(!v[x]){
			a[r+2]=x;
			v[x]=r+2;
		}
		r--;
		if(x==0){
			break;
		}
		if(x==1){
			break;
		}
	}
	while(l<=n-1){
		int x=query(l,n-1);
		if(!v[x]){
			a[l]=x;
			v[x]=l;
		}
		l++;
		if(x==0){
			break;
		}
		if(x==1){
			break;
		}
	}
	l=min(v[0],v[1]),r=max(v[0],v[1]);
	for(int i=l+1;i<r;i++){
		if(a[i]==-1) q.push(i);
	}
	for(int i=2;i<=n-1;i++){
		if(v[i]){
			if(v[i]<l){
				for(int j=v[i]+1;j<=l-1;j++){
					if(a[j]==-1) q.push(j);
				}
				l=v[i];
			}
			else{
				for(int j=r+1;j<v[i];j++){
					if(a[j]==-1) q.push(j);
				}
				r=v[i];
			}
		}
		else{
			a[q.front()]=i;
			q.pop();
		}
	}
	for(int i=1;i<=n;i++){
		ans.push_back(a[i]);
	}
    return ans;
}
