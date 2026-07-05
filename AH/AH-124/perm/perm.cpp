#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
	//freopen("perm2.in","r",stdin);
	//freopen("1.out","w",stdout);
	return ;
}
struct Node{
	int p,v;
	friend bool operator<(const Node &a,const Node &b){
		return a.v<b.v;
	}
};
Node mk(int p,int v){
	Node ans;
	ans.p=p;
	ans.v=v;
	return ans;
}
const int N=30005;
Node P[N];
int vis[N],mnp[N],mnb[N];
//vector<Node>P;//
std::vector<int> perm(int n) {
	int i;
	int pos0=0;
	std::vector<int>ans;
	for(int i=1;i<=n;i++){
		ans.push_back(0);
	}
	for(i=n-1;i>=1;i--){
		mnb[i+1]=query(0,i-1);
		if(mnb[i+1]==0){
			pos0=i+1;
			break;
		}
	}
	if(!pos0){
		pos0=1;
	}
	for(int i=1;i<pos0;i++){
		mnp[i]=query(i,n-1);
	}
	int cnt=0;
	ans[pos0-1]=0;
	vis[0]=1;
	for(int i=1;i<pos0;i++){
		if(i==1||mnp[i]!=mnp[i-1]){
			ans[i-1]=mnp[i];
			//std::cout<<"AAA "<<i-1<<' '<<ans[i-1]<<'\n';
			vis[mnp[i]]=1;
		}else{
			P[++cnt]=mk(i,mnp[i]+1);
		}
	}
	for(int i=n;i>pos0;i--){
		if(i==n||mnb[i]!=mnb[i+1]){
			ans[i-1]=mnb[i];
			vis[mnb[i]]=1;
		}else{
			P[++cnt]=mk(i,mnb[i]+1);
		}
	}
	sort(P+1,P+cnt+1);
	int j=-1;
	int l=cnt;
	for(int i=1;i<=l;i++){
		j++;
		while(vis[j]){
			j++;
		}
		ans[P[i].p-1]=j;
	}
	cnt=0;
	for(int i=0;i<=n;i++){
		vis[i]=0;
	}
    return ans;
}
