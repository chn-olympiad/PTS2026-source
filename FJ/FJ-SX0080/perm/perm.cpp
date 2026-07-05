#include "perm.h"
#include <iostream>
using namespace std;
int c;
void init(int x,int t){
	c=x;
}
const int N=3e4+10;
// bool vis[N];
// std::vector<int> perm1(int n){
// 	for(int i=0;i<n;++i)vis[i]=0;
// 	int l=0,r=n-1;
// 	while(l<r){
// 		int mid=(l+r)>>1;
// 		if(query(l,mid)){
// 			r=mid;
// 		}
// 		else l=mid+1;
// 	}
// 	int L=l,R=l,x=1;
// 	vector<int> ans(n,-1);
// 	ans[l]=0;
// 	vis[0]=1;
// 	while(x!=n){
// 		int y;
// 		if(L!=0&&(y=query(0,R))>x){
// 			l=0,r=L-1;
// 			while(l<r){
// 				int mid=(l+r)>>1;
// 				y=query(mid+1,R);
// 				if(y>x){
// 					l=mid+1;
// 				}
// 				else r=mid;
// 			}
// 			y=query(l,R);
// 			ans[l]=x;
// 			vis[x]=1;
// 			for(int i=l+1,j=0;i<R;++i){
// 				while(vis[j]&&j<y)++j;
// 				if(j>=y)break;
// 				if(ans[i]==-1){
// 					ans[i]=j;
// 					vis[j]=1;
// 				}
// 			}
// 			L=l;
// 			x=y;
// 			// continue;
// 		}
// 		else if(R!=n-1&&(y=query(L,n-1))>x){
// 			l=R+1,r=n-1;
// 			while(l<r){
// 				// cerr<<l<<" "<<r<<"\n";
// 				int mid=(l+r)>>1;
// 				y=query(L,mid);
// 				if(y>x){
// 					r=mid;
// 				}
// 				else l=mid+1;
// 			}
// 			ans[l]=x;
// 			vis[x]=1;
// 			y=query(L,r);
// 			for(int i=L+1,j=0;i<l;++i){
// 				while(vis[j]&&j<y)++j;
// 				if(j>=y)break;
// 				if(ans[i]==-1){
// 					ans[i]=j;
// 					vis[j]=1;
// 				}
// 			}
// 			R=l;
// 			x=y;
// 	// cout<<y;
// 		}
// 		// cerr<<L<<" "<<R<<" "<<x<<"\n";
// 	}
// 	return ans;
// }
// std::vector<int> perm2(int n){
// 	int x=n;
// 	vector<int> ans(n);
// 	for(int i=n-2,l=0,r=n-1;i>=0&&x;--i){
// 		int y=query(0,i);
// 		ans[r--]=y;
// 		for(int j=x-1;j>y;--j,++l)ans[l]=j;
// 		x=y;
// 	}
// 	return ans;
// }
// std::vector<int> perm3(int n){
// 	for(int i=0;i<n;++i)vis[i]=0;
// 	int x=n;
// 	vector<int> ans(n);
// 	for(int i=n-2,l=0,r=n-1;i>=0&&x;--i){
// 		int y=query(0,i);
// 		if(y==x){
// 			for(int j=n-1;j>=0;--j){
// 				if(!vis[j]){
// 					vis[j]=1;
// 					ans[r--]=j;
// 					break;
// 				}
// 			}
			
// 		}
// 		else ans[r--]=y,vis[y]=1;
// 		x=y;
// 		// cerr<<x<<"\n";
// 	}
// 	// for(int i:ans)cout<<i<<" ";
// 	// 	cout<<"\n";
// 	return ans;
// }
std::vector<int> perm(int n){
	// for(int i=0;i<n;++i)vis[i]=0;
	bool op=0;
	int lans=query(1,n-1),rans;
	int x=n;
	vector<int> ans(n),a;
	for(int l=0,r=n-1;l<r;){
		if(!op)rans=query(l,r-1);
		else lans=query(l+1,r);
		// cerr<<lans<<" "<<rans<<"\n";
		if(rans>lans){
			if(rans==x){
				ans[r--]=a.back();
				a.pop_back();
			}
			else{
				ans[r--]=rans;
				for(int i=rans+1;i<x;++i)a.push_back(i);
			}
			x=rans;
			op=0;
		}
		else{
			if(lans==x){
				ans[l++]=a.back();
				a.pop_back();
			}
			else{
				ans[l++]=lans;
				for(int i=lans+1;i<x;++i)a.push_back(i);
			}
			x=lans;
			op=1;
		}
		// x=y;
		// cerr<<x<<"\n";
	}
	return ans;
}
// std::vector<int> perm(int n){
// 	if(c<=8||c==13||c==14)return perm1(n);
// 	if(c==9||c==10) return perm3(n);
// 	if(c==11||c==12)return perm2(n);
// 	return perm4(n);
// }