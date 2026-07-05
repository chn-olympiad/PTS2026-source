#include<bits/stdc++.h>
#include"perm.h"
const int maxn=3e4+4;
int val[maxn];
bool vis[maxn];
int pre[maxn],nxt[maxn];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	//std::cout<<"die\n";
    int lst=n+3,pos=0;
    for(int i=0;i<n;i++){ 
		val[i]=-1;
		vis[i]=0;
		nxt[i]=pre[i]=0;
	}
    for(int i=n-1;i>=1;i--){
		int now=query(0,i-1);
		//std::cout<<i-1<<" "<<now<<" "<<lst<<" "<<val[lst]<<"\n";
		if(lst>n or now<val[lst]){
			nxt[i]=lst;
			val[i]=now;lst=i;vis[now]=1;
			if(now==0) {
		//		std::cout<<"!!";
				pos=i;
				break;
			}
		}
		else{
			nxt[i]=lst;
		}
	}
	//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
	/*
	0 1
	6
	4 2 3 5 0 1
	*/
	//std::cout<<"!!"<<pos<<"\n";
	lst=-1;
	for(int i=0;i<pos;i++){
		int now=query(i+1,n-1);
		if(lst<0 or now<val[lst]){
			pre[i]=lst;
			val[i]=now;lst=i;vis[now]=1;
		}
		else{
			pre[i]=lst;
		}
	}
	
	int p=0,l=pos,r=pos;
	while(p<n){
		while(p<n and vis[p]) p++;
		if(p==n) break;
		while(l>=0 and val[l]!=-1) l--;
		while(r<n and val[r]!=-1) r++;
	//	std::cout<<p<<" "<<l<<" "<<r<<" "<<val[pre[l]]<<"\n";
		if(l<0 or val[pre[l]]>p){
			val[r++]=p; p++;
		}
		else{
			val[l--]=p; p++;
		}
	}
	std::vector<int> res;
	for(int i=0;i<n;i++) res.push_back(val[i]);
	return res;
}

