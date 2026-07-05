#include "starmap.h"
#include <bits/stdc++.h>
#define maxn 10
using namespace std;
int nn,a[maxn],ans,pos;
bitset<maxn>vis[maxn];
unordered_map<bitset<maxn>,bool>obj;
bitset<maxn>use[1200005];
void init(int c, int t) {
    return;
}
bitset<maxn*maxn/2> cal(int p){
	bitset<maxn*maxn/2>s;
	int cnt=0,idx=0;
	for(int i=1;i<=nn;i++){
		for(int j=i+1;j<=nn;j++){
			s[++cnt]=vis[i][j];
			if(!s[cnt]) idx++;
		}
	}
	if(idx>ans) ans=idx,pos=p;
	return s;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ans=0,pos=0;
    nn=n;
    for(int i=1;i<=n;i++){
    	for(int j=i+1;j<=n;j++) vis[i][j]=1;
	}
    for(int i=1;i<=m;i++){
    	int us=min(u[i-1],v[i-1]),vs=max(u[i-1],v[i-1]);
		vis[us][vs]=0;
	}
	if(k==2){
		report(n*(n-1)/2);
		vector<int>x;
		x.push_back(0);
		x.push_back(0);
		for(int i=1;i<=n;i++){
    		for(int j=i+1;j<=n;j++){
    			if(vis[i][j]) x[0]=i,x[1]=j,invert(x);
			}
		}
		return;
	}
	srand(time(0));
	for(int t=1;t<=min(100000000/n/n/2,1000005);t++){
		use[t]&=use[0];
		for(int i=1;i<=n;i++) a[i]=i;
 	    random_shuffle(a+1,a+n+1);
 	    for(int i=1;i<=k;i++){
 	    	use[t][a[i]]=1;
			for(int j=i+1;j<=k;j++){
 	    		int us=min(a[i],a[j]),vs=max(a[i],a[j]);
 	    		vis[us][vs].flip();
			}
		}
		cal(t);
	}
	report(ans);
	for(int i=1;i<=pos;i++){
		obj[use[i]]^=1;
	}
	for(int i=1;i<=pos;i++){
		if(!obj[use[i]]) continue;
		vector<int>ins;
		for(int j=1;j<=n;j++){
			if(use[i][j]) ins.push_back(j);
		}
		obj[use[i]]=0;
		invert(ins);
	}
}
