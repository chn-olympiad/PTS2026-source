#include<bits/stdc++.h>
#define pb push_back
#include"perm.h"
using namespace std;
void init(int c,int t){
	
}
const int sz=30000;
int l,r,x,mn,q,p[sz+5],cur,lstl,lstr;
bool f[sz+5];
vector<int>res;
vector<int>perm(int n){
	for(int i=0;i<n;i++) f[i]=0;
	l=0,r=n-1,x=n-1;
	lstl=p[0]=query(1,n-1);
	lstr=p[n-1]=query(0,n-2);
	f[p[0]]=f[p[n-1]]=1;
	while(l+1!=r){
		if(lstl>lstr)
			while(l+1!=r){
				++l,cur=query(l+1,r);
				if(lstl==cur){
					while(f[x]) --x;
					p[l]=x--;
				}
				else{
					p[l]=cur;
					f[cur]=1;
					lstl=cur;
					break;
				}
			}
		else while(l+1!=r){
			--r;cur=query(l,r-1);
			if(lstr==cur){
				while(f[x]) --x;
				p[r]=x--;
			}
			else{
				p[r]=cur;
				f[cur]=1;
				lstr=cur;
				break;
			}
		}
	}
	res.clear();
	for(int i=0;i<n;i++) res.pb(p[i]);
	return res;
}
