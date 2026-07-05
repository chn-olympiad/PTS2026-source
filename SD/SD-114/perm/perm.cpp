#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30010;
int nn;
int qq[2][N];
set<pair<int,int>> stl,str;
void init(int c, int t) {
    return;
}
int Q(int op,int x){
	if(qq[op][x]!=-1){
		return qq[op][x];
	}
	if(op==0){
		qq[op][x]=query(0,x);
		str.insert({qq[op][x],x});
		return qq[op][x];
	}else{
		qq[op][x]=query(x,nn-1);
		stl.insert({qq[op][x],-x});
		return qq[op][x];
	}
}
vector<int> perm(int n){
	nn=n;
	for(int i=0;i<n;i++){
		qq[0][i]=qq[1][i]=-1;
	}
	stl.clear();
	str.clear();
	//找到0的位置
	//先查询一下[0,id]&[id,n)两个区间（为以后判断在左或在右
	//找i的位置，先判在左还是在右然后二分
	//在那些已经判过的区间中找到最后一个anser<=i和第一个anser>i的地方
	//在之中二分， 
	int l=0,r=n-1,id=0;
	while(l<=r){
		int mid=(l+r)>>1;
		int x=Q(0,mid);
		if(x==0){
			id=mid;
			l=mid+1;
		}else{
			r=mid-1;
		}
	} 
	id++;
//	printf("!@@%d\n",id);
	vector<int> ans(n);
	ans[id]=0;
	l=id,r=id;
	set<int> st;
	for(int i=1;i<n;i++){
//		printf("%d\n",i);
//		printf("%d %d\n",l,r);
		int L=Q(0,r),R=Q(1,l);
		if(L>i&&R>i){
			ans[*st.begin()]=i;
//			printf("!%d\n",*st.begin());
			st.erase(st.begin());
			continue;
		}else{
			if(L<=i){
				auto it=str.upper_bound(make_pair(i,n));
				int id2=n-1;
				if(it!=str.end()){
					id2=(*it).second;
				}
				int id1=(*(--it)).second+1;
//				printf("%d %d\n",id1,id2);
				int ll=id1,rr=id2,best=id2;
				while(ll<=rr){
					int mid=(ll+rr)>>1;
					if(Q(0,mid)>i){
						best=mid;
						rr=mid-1;
					}else{
						ll=mid+1;
					}
				}
//				printf("@%d\n",best);
				ans[best]=i;
				for(int j=r+1;j<best;j++){
					st.insert(j);
				}
				r=best;
			}else{
				auto it=stl.upper_bound(make_pair(i,n));
				int id2=0;
				if(it!=stl.end()){
					id2=(*it).second;
				}
				id2*=-1;
				int id1=(*(--it)).second;
				id1*=-1;
				id1--;
//				printf("%d %d\n",id2,id1);
				int ll=id2,rr=id1,best=id2;
				while(ll<=rr){
					int mid=(ll+rr)>>1;
					if(Q(1,mid)>i){
						best=mid;
						ll=mid+1;
					}else{
						rr=mid-1;
					}
				}
//				printf("#%d\n",best);
				ans[best]=i;
				for(int j=best+1;j<l;j++){
					st.insert(j);
				}
				l=best;
			}
		}
	}
	return ans;
}
