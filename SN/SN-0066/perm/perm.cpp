//T1 交互吗，警告一次。 
//研究了 30min 终于会用交互库了 
//人生第一次写函数式交互是省选 day2T1，没想到吧。
//搓了个极限数据测速发现 TLE 卡了一辈子常，最后定睛一看，您猜怎么着？
//这个交互库写了个 n^2 的？？？？？ 
//第一次写完放虚拟机上 CE 了，紧张刺激。 
#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t){
    return;
}
int que(int l,int r){
	int t=query(l-1,r-1);
//	std::cerr<<"查询 "<<l<<" "<<r<<" 结果为 "<<t<<'\n';
	return t;
}
int col[30030],vis[30030];
std::set<int> st;
std::vector<int> p;
std::vector<int> perm(int n){
	p.clear();
	for(int i=0;i<=n;i++) col[i]=-1,vis[i]=0;
	st.clear();
	for(int i=1;i<=n+1;i++) st.insert(i);
	int l=1,r=n;
	while(l<=r){
		int mid=(l+r)>>1;
		if(que(1,mid)>0) r=mid-1;
		else             l=mid+1;
	}
	vis[0]=1;
	int now=1;
	col[r+1]=0;
	int L=r+1,R=r+1;
//	std::cerr<<"0 在 "<<r+1<<'\n';
	st.erase(r+1);
	while(now<n){
//		std::cerr<<now<<'\n';
//		for(int i=1;i<=n;i++){
//			std::cerr<<col[i]<<' ';
//		}
//		std::cerr<<'\n';
//		std::cerr<<"目前区间："<<L<<" "<<R<<"\n";
		if(que(1,R)>now){
//			std::cerr<<"当前查询左区间！\n";
			l=1,r=L;
			while(l<=r){
				int mid=(l+r)>>1;
				if(que(mid,R)>now) l=mid+1;
				else                 r=mid-1;
			}
			int x=l-1;
//			std::cerr<<now<<" 在 "<<x<<'\n';
			st.erase(x);
			col[x]=now;
			vis[now]=1;
			L=x;
			int t=que(L,R),j=now+1;
			for(auto i=st.lower_bound(L+1);(*i)<R&&j<t;){
				col[*i]=j;
				vis[j]=1;
				j++;
//				if(now==20407) std::cerr<<"将 "<<j<<" 填到 "<<*i<<"\n";
				i=st.erase(i);
			}
			now=t;
		}
		else{
//			std::cerr<<"当前查询右区间！\n";
			l=R,r=n;
			while(l<=r){
				int mid=(l+r)>>1;
				if(que(L,mid)>now) r=mid-1;
				else                 l=mid+1;
			}
			int x=r+1;
//			std::cerr<<now<<" 在 "<<x<<'\n';
			st.erase(x);
			col[x]=now;
			vis[now]=1;
			R=x;
			int t=que(L,R),j=now+1;
//			std::cerr<<t<<' '<<R<<"\n";
			for(auto i=st.lower_bound(L+1);(*i)<R&&j<t;){
				col[*i]=j;
				vis[j]=1;
				j++;
//				if(now==20407) std::cerr<<"将 "<<j<<" 填到 "<<*i<<"\n";
				i=st.erase(i);
			}
//			if(now==20407) exit(0);
			now=t;
		}
	}
	if(st.size()>1){
		int j=1;
		for(auto i=st.lower_bound(1);*i<=n;){
			while(vis[j]) j++;
			if(j>n) break;
			col[*i]=j;
			vis[j]=1;
			j++;
	//		std::cerr<<"将 "<<j<<" 补到 "<<*i<<"\n";
			i=st.erase(i);
		}
	}
	for(int i=1;i<=n;i++){
//		std::cerr<<col[i]<<' ';
		p.push_back(col[i]);
	}
    return p;
}
/*
0 1
10
7 6 5 8 2 4 0 3 1 9 
*/
