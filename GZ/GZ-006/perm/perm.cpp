#include "perm.h"
#define PII pair<int,int>
#include <bits/stdc++.h>
#define upp(a,x,y) for(int a=x;a<=y;a++)
#define dww(a,x,y) for(int a=x;a>=y;a--)
#define pb push_back
void init(int c,int t) {
	return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n,-1),sum1(n,0),sum2(n,0);
	int now=1;
	int zr=-1;
	do {
		sum1[now]=query(now,n-1);
		if(sum1[now]==0) {
			zr=now-1;
			break;
		}
		now++;
		if(now==n) {
			zr=n-1;
			break;
		}
	}while(1);
	upp(i,zr,n-2) sum2[i]=query(0,i);
	sum1[0]=sum2[n-1]=n;
	ans[zr]=0;
	
	std::vector<int> ll,rr;
	std::vector<int> tl,tr;
	std::vector<bool> st(n+1,0);
	
	if(sum2[zr]!=1) {
		upp(i,1,sum2[zr]-1) tl.pb(i);
		reverse(tl.begin(),tl.end());
	}
	else if(sum1[zr]!=1) {
		upp(i,1,sum1[zr]-1) tr.pb(i);
		reverse(tr.begin(),tr.end());
	}
	
	int pt=zr+1,v=sum2[zr],la=zr;
	
	while(v<n) {
		if(sum2[pt]>v) {
			ans[pt]=v;
			st[v]=1;
			la=pt,v=sum2[pt];
		}
		pt++;
	}
	//right
	
	pt=zr-1,v=sum1[zr],la=zr;
	while(v<n) {
		if(sum1[pt]>v) {
			ans[pt]=v;
			st[v]=1;
			la=pt,v=sum1[pt];
		}
		pt--;
	}
	
	
	pt=zr+1,v=sum2[zr],la=zr;
	
	std::vector<int> vec,vec1;
	
	while(v<n) {
		if(sum2[pt]>v) {
			ans[pt]=v;
			st[v]=1;
			int pl=la+1;
			upp(i,la+1,pt-1) {
				pl=i;
				while(tr.size()&&st[tr.back()]) tr.pop_back();
				if(tr.size()&&tr.back()<sum2[pt]) {
					st[tr.back()]=1;
					ans[i]=tr.back();
					tr.pop_back();
				}
				else vec.pb(i);
			}
			upp(i,v+1,sum2[pt]-1) {
				if(!st[i]) {
					if(vec.size()) {
						ans[vec.back()]=i;
						st[i]=1;
						vec.pop_back(); 
					}
					else ll.pb(i);
				}
			}
			la=pt,v=sum2[pt];
		}
		pt++;
	}
	//right
	
	while(vec.size()) vec1.pb(vec.back()),vec.pop_back();
	
	pt=zr-1,v=sum1[zr],la=zr;
	while(v<n) {
		if(sum1[pt]>v) {
			ans[pt]=v;
			st[v]=1;
			int pl=pt+1;
			upp(i,pt+1,la-1) {
				pl=i;
				while(tl.size()&&st[tl.back()]) tl.pop_back();
				if(tl.size()&&tl.back()<sum1[pt]) {
					st[tl.back()]=1;
					ans[i]=tl.back();
					tl.pop_back();
				}
				else vec1.pb(i);
			}
			upp(i,v+1,sum1[pt]-1) {
				if(!st[i]) {
					if(vec1.size()) {
						ans[vec1.back()]=i;
						st[i]=1;
						vec1.pop_back();
					}
					else rr.pb(i);
				}
			}
			la=pt,v=sum1[pt];
		}
		pt--;
	}
	//left
	
	
	upp(i,0,n-1) if(ans[i]==-1) {
		while(ll.size()&&st[ll.back()]) ll.pop_back();
		while(rr.size()&&st[rr.back()]) rr.pop_back();
		if(i<zr) {
			st[ll.back()]=1;
			ans[i]=ll.back(),ll.pop_back();
		}
		else {
			st[rr.back()]=1;
			ans[i]=rr.back(),rr.pop_back();
		}
	}
	while(ll.size()&&st[ll.back()]) ll.pop_back();
	while(rr.size()&&st[rr.back()]) rr.pop_back();
	
	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/

