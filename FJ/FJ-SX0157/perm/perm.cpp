#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5;
struct node{
	int pos,val;
}q[maxn];
int a[maxn],b[maxn],f[maxn];
bool cmp(node a,node b){return a.val<b.val;}
void init(int c, int t) {
    return;
}
vector<int>ans,p;
vector<int> perm(int n) {
	ans.clear();
	p.clear();
	if(n==1){
		ans.push_back(0);
		return ans;
	}
	for(int i=0;i<n;i++) a[i]=b[i]=f[i]=0;
	int pos=0,lst=n;
	for(int i=n-1;i;i--){
		int k=query(0,i-1);
		if(k<lst){
			b[i]=k;
			f[b[i]]=1;
			if(!k){
				pos=i;
				break;
			}
		}
		else a[i]=lst;
		lst=k;
	}
	lst=n;
	for(int i=0;i<pos;i++){
		int k=query(i+1,n-1);
		//cout<<k<<' ';
		if(k<lst){
			b[i]=k;
			f[b[i]]=1;
			if(!k) break;
		}
		else a[i]=lst;
		lst=k;
	}
	//cout<<endl;
	for(int i=0;i<n;i++){
		//cout<<f[i]<<' ';
		if(!f[i]) p.push_back(i);
		else f[i]=0;
	}
	//cout<<endl;
	int tot=0;
	for(int i=0;i<n;i++)
		if(a[i]) q[++tot].pos=i,q[tot].val=a[i];
	sort(q+1,q+tot+1,cmp);
	sort(p.begin(),p.end());
	for(int i=0;i<p.size();i++) b[q[i+1].pos]=p[i];
	for(int i=0;i<n;i++) ans.push_back(b[i]);
    return ans;
}
/*
星图铺就的，未必是归途
但有人循着它，便不算迷路

但前路的星，又何尝不是背后的星的投影呢
在星海中，我何时才能找到那抹旧梦
在光洋中，我何曾有过自己一瞬的新思

只有回头看，才发现自己的光与脚印
*/
