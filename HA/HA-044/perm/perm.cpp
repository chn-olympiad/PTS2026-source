#include <bits/stdc++.h>
#include "perm.h"

namespace shw{
	using namespace std;
	const int MAXN=3e4+10;
	int C,T,pos;
	int l[MAXN],r[MAXN];
	int rs[MAXN],ls[MAXN];
	bool vis[MAXN];
	vector<int> buc[MAXN];
	struct Q{
		int r,x;
		bool operator<(Q b) const {
			return r>b.r;
		}
	};
	priority_queue<Q> q;
	void init(int c,int t){
		C=c,T=t;
	    return;
	}
	vector<int> perm(int n){
		vector<int> vec(n);
		for(int i=0;i<=n;i++) ls[i]=rs[i]=0,l[i]=r[i]=0x3f3f3f3f,vis[i]=false,buc[i].clear();
		while(!q.empty()) q.pop();
		for(pos=n-2;pos>=0;pos--){
			ls[pos]=query(0,pos);
			if(ls[pos]==0) break;
		}
		pos++;
		for(int i=1;i<=pos;i++) rs[i]=query(i,n-1);
		rs[0]=ls[n-1]=n;
		for(int i=pos,x=0;i<n;i++){
			if(x<ls[i]) vis[x]=true,l[x]=r[x]=i;
			while(x<ls[i]){
				if(!vis[x]) r[x]=i-1;
				x++;
			}
//			cout<<"ls "<<i<<" "<<ls[i]<<endl;
		}
		for(int i=pos,x=0;i>=0;i--){
			if(x<rs[i]) vis[x]=true,l[x]=r[x]=i;
			while(x<rs[i]){
				if(!vis[x]) l[x]=i+1;
				x++;
			}
//			cout<<"rs "<<i<<" "<<rs[i]<<endl;
		}
//		for(int i=0;i<n;i++) cout<<vis[i]<<" "<<i<<" "<<l[i]<<" "<<r[i]<<endl;
		for(int i=0;i<n;i++) buc[l[i]].push_back(i);
		for(int i=0;i<n;i++){
			for(int x:buc[i]){
				q.push({r[x],x});
			}
			Q tmp=q.top();
			q.pop();
			vec[i]=tmp.x;
		}
	    return vec;
	}
}
void init(int c, int t) {
    shw::init(c,t);
}
std::vector<int> perm(int n) {
    return shw::perm(n);
}
