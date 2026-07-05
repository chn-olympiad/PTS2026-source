#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int nxt[N],ans[N];
queue<int> q;
vector<int> res;
void init(int c,int t){
    return;
}
vector<int> perm(int n){
	int l=n-1,r=n-1,mx=1;
    for(int i=0;i<n;i++) nxt[i]=ans[i]=0;
    nxt[0]=n;
   	for(int i=1;i<n;i++){
   		nxt[i]=query(i,n-1);
   		if(nxt[i]==0){ l=r=i-1; break; }
	}
	while(l>0||r<n-1){
		if(nxt[l]>mx){
			while(1){
				int y=query(l,r+1);
				if(y>mx){
					r++; ans[r]=mx;
					for(int i=mx+1;i<y;i++){
						ans[q.front()]=i; q.pop();
					} 
					mx=y; break;	
				}else{
					r++; q.push(r);
				}
			} 
		}else{
			while(1){
				int y=(r==n-1?nxt[l-1]:query(l-1,r));
				if(y>mx){
					l--; ans[l]=mx;
					for(int i=mx+1;i<y;i++){
						ans[q.front()]=i; q.pop();
					} 
					mx=y; break;	
				}else{
					l--; q.push(l);
				}
			}
		}
	}
	res.clear();
	for(int i=0;i<n;i++) res.push_back(ans[i]);
	return res;
}
