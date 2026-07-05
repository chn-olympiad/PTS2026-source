#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
}
const int N=3e4+10;
int l[N],r[N],mid,p[N],ans[N],a[N],cnt;
vector<int> v;
queue<int> q;
std::vector<int> perm(int n){
	cnt=0;
	mid=1;
	v.clear();
	while(!q.empty()){
		q.pop();
	}
	for(int i=1;i<=n;i++){
		ans[i]=0;
	}
	for(int i=1;i<=n;i++){
		int x;
		if(i==1)x=n;
		else x=query(i-1,n-1);
		if(!x){
			break;
		}
		mid=i;
		l[i]=x;
		if(i!=1&&l[i]!=l[i-1]){
			a[++cnt]=x;
			p[x]=i-1;
		}
	}
	for(int i=n;i>=mid;i--){
		if(i==n)r[i]=n;
		else r[i]=query(0,i-1);
		if(i!=n&&r[i]!=r[i+1]){
			a[++cnt]=r[i];
			p[r[i]]=i+1;
		}
	}
	sort(a+1,a+cnt+1);
	int x=mid,y=mid;
	for(int i=1;i<=cnt;i++){
		ans[p[a[i]]]=a[i];
		if(p[a[i]]<x){
			for(int j=p[a[i]]+1;j<x;j++){
				q.push(j);
			}
		}else{
			for(int j=y+1;j<p[a[i]];j++){
				q.push(j);
			}
		}
		for(int j=a[i-1]+1;j<a[i];j++){
			ans[q.front()]=j;
			q.pop();
		}
		x=min(x,p[a[i]]);
		y=max(y,p[a[i]]);
	}
	for(int i=a[cnt]+1;i<n;i++){
		ans[q.front()]=i;
		q.pop();
	}
	for(int i=1;i<=n;i++){
		v.push_back(ans[i]);
	}
	return v;
}
