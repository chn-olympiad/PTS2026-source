#include <bits/stdc++.h>
#include "perm.h"
#define pr pair<int,int>
#define mk make_pair
using namespace std;
int cid,T;
void init(int c, int t) {
    cid=c,t=T;
	return;
}
std::vector<int> perm(int n) {
	vector<int>ans,vis,st,qyr;
	
	ans.resize(n,-1),vis.resize(n,0),qyr.resize(n);qyr[n-1]=n;
    int l=0,r=n-1,mid,tmp,tp=0,pos,la,ql,qr,inf=n*10;
    if(0){l=r=pos=0;}
	else{
		pos=n-2;
		while(pos>=0){
			qyr[pos]=query(0,pos);
			if(!qyr[pos]) break; 
			--pos;
		}
		++pos;
	}ans[l=r=pos]=0;
	ql=qyr[l];qr=query(r,n-1);
	// cout<<n<<" "<<pos<<" "<<l<<" "<<r<<" "<<ql<<" "<<qr<<' '<<666<<endl;
	// return ans;
	int s=0,now;//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
	while(0<l||r+1<n){
		// cout<<l<<' '<<r<<" "<<ql<<" "<<qr<<"\n";
		// if(s==2) return ans;
		if(r<n-1&&(ql<qr||l==0)){
			// cout<<"111\n";
			tmp=ql;
			while(ql==tmp){
				++r;
				ql=qyr[r];
				// cout<<ql<<" "<<r<<"\n";
			}
			ans[r]=tmp,vis[tmp]=1,st.push_back(r);
		}// rl
		else{
			// cout<<"222\n";
			tmp=qr;
			while(qr==tmp){
				--l;
				qr=l?query(l,n-1):n;
			}
			ans[l]=tmp,vis[tmp]=1,st.push_back(l);
		}// l
	}
	l=r=pos,now=1;
	// for(int i=0;i<n;i++) cout<<ans[i]<<" ";
	// cout<<'\n';
	// cout<<"st:";
	for(int i:st){
		// cout<<i<<" ";
		while(i<l){
			while(vis[now]) ++now;
			--l;
			if(ans[l]==-1)
				ans[l]=now,vis[now]=1;
		}while(r<i){
			while(vis[now]) ++now;
			++r;
			if(ans[r]==-1)
				ans[r]=now,vis[now]=1;
		}
	}
    return ans;
}
