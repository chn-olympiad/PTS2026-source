#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
int p[100005],t[100005];
std::pair<int,int>vis[100005]; 
std::vector<int> perm(int n) {
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
	int q;
	for(int i=0;i<=n;i++)vis[i]={0,0},p[i]=t[i]=0;
	std::vector<std::pair<int,int>>w;
	int lst=0,nw=1;
	n--;
	
//	for(int i=0;i<w.size();i++)std::cout<<w[i].second<<' ';
	for(int i=1;i<=n;i++){
		q=query(i,n);
//		std::cout<<q<<" ";
		p[i-1]=q;
		t[q]=1;
		if(q==0){
			q=i-1;
			break;
		} 
		if(i!=1){
			if(lst!=q)nw=1;
			else {
				w.push_back({lst,i-1});
				nw++;
			}
		}
		if(i==n){
			q=n;
			break;
		}
		lst=q;
	}
	lst=0,nw=1;
	for(int i=n-1;i>=q;i--){
		int x=query(0,i);
//		std::cout<<x<<" "<<i<<"\n";
		p[i+1]=x;
		t[x]=1;
		if(i!=n-1){
			if(lst!=x)nw=1;
			else {
				
				w.push_back({lst,i+1});
				nw++;
			}
		}
		lst=x;
	}
	sort(w.begin(),w.end());
	lst=n;
	for(int i=w.size()-1;i>=0;i--){
		while(t[lst]==1&&lst>0)lst--;
		p[w[i].second]=lst;
		lst--;
	}
	std::vector<int>a;
	for(int i=0;i<=n;i++)a.push_back(p[i]);
    return a;
}
