#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
#define vi vector<int>
#define pii pair<int,int>
#define fi first
#define se second
#define vpi vector<pii>
int cid,tt;
void init(int c,int t){
	cid=c;
	tt=t;
}
vi perm(int n){
//	return std::vector<int>{4, 2, 3, 5, 0, 1};
	vi a(n,-1);
//	if(1<=cid&&cid<=3){
		a[0]=query(1,n-1);
		a[n-1]=query(0,n-2);
//		cerr<<0<<":"<<a[0]<<"\n";
//		cerr<<n-1<<":"<<a[n-1]<<"\n";
		int nw=a[0];
		for(int i=1;i<n-1&&nw!=0;i++){
			if(a[i]==0)break;
			int x=query(i+1,n-1);
			if(x!=nw){
				a[i]=x;
				nw=x;
			}else{
				a[i]=-nw-1;
			}
//			cerr<<i<<":"<<a[i]<<"\n";
		}
//		return std::vector<int>{4, 2, 3, 5, 0, 1};
		nw=a[n-1];
		for(int i=n-2;i>0&&nw!=0;i--){
			if(a[i]==0)break;
			int x=query(0,i-1);
			if(x!=nw){
				a[i]=x;
				nw=x;
			}else{
				if(a[i]<0){
					a[i]=min(-nw-1,a[i]);
				}
			}
//			cerr<<i<<":"<<a[i]<<"\n";
		}
		vi vis(n,0);
		vpi v;
		for(int i=0;i<n;i++){
			if(a[i]<0){
				v.push_back({-a[i]-1,i});
			}else vis[a[i]]=1;
		}
		sort(v.begin(),v.end());
		nw=0;
		for(int i=0;i<n;i++){
			if(vis[i]==1)continue;
			a[v[nw].se]=i;++nw;
		}
//		for(int i=0;i<n;i++){
//			cerr<<i<<":"<<a[i]<<"\n";
//		}
		return a;
//	}
}
