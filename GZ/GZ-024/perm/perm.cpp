//GZ-024
#include <bits/stdc++.h>
#include "perm.h" 
using namespace std;
using ll=long long;
using db=double;
constexpr int N=3e4+9,INF=0x3f3f3f3f;
constexpr ll mod=998244353,B=131;
inline ll pair_hash(ll x,ll y){
	return (x*B%mod+y*B%mod*B%mod)%mod;
}
inline ll pair_hash_pro(ll x,ll y){
	return ((x*B%mod*B%mod)^(y*B%mod))%mod;
}
unordered_map<ll,int> qq1,qq2;
bitset<N> vis;
void init(int c,int t){
    return ;
}
inline int que(int l,int r){
	ll hs=pair_hash(l,r),hss=pair_hash_pro(l,r);
	if(qq1.count(hs)&&qq2.count(hss)&&qq1[hs]==qq2[hss]) return qq1[hs];
	qq1[hs]=qq2[hss]=query(l,r);
	return qq1[hs];
}
vector<int> perm(int n){
	vis.reset();
	qq1.clear(),qq2.clear();
	vector<int> work(n);
	int stl=0,str=0;
	for(int i=0;i<=n-1;i++){
		int q=que(0,i);
		if(q>0){
			work[i]=0;
			vis[i]=1;
			if(q>1){
				for(int j=i-1;j>=0;j--){
					int q1=que(j,i);
					if(q1>1){
						work[j]=1;
						vis[j]=1;
						stl=j;
						str=i;
						break;
					}
				}
			}
			else{
				for(int j=i+1;j<=n-1;j++){
					int q1=que(i,j);
					if(q1>1){
						work[j]=1;
						vis[j]=1;
						stl=i;
						str=j;
						break;
					}
				}
			}
			break;
		}
	}
	for(int i=2;i<=n-1;i++){
		int q=que(stl,str);
		if(q>i){
			for(int j=stl+1;j<=str-1;j++){
				if(vis[j]==0){
					work[j]=i;
					vis[j]=1;
					break;
				}
			}
			continue;
		}
		q=que(0,str);
		if(q>i){
			for(int j=stl-1;j>=0;j--){
				int q1=que(j,str);
				if(q1>i){
					work[j]=i;
					vis[j]=1;
					stl=j;
					break;
				}
			}
		}
		else{
			for(int j=str+1;j<=n-1;j++){
				int q1=que(stl,j);
				if(q1>i){
					work[j]=i;
					vis[j]=1;
					str=j;
					break;
				}
			}
		}
	}
	return work;
}
