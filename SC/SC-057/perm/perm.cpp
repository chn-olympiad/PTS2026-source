#include "perm.h"
//#include <bits/stdc++.h>
//using namespace std;
#include <map>
#include <set>
//#include <pair.h>
//int query(int l,int r){
//	cout << l << ' ' << r << '\n';
//	int x;cin>>x;
//	return x;
//}

namespace MyCodeWorkUsed{
	
	int pos=0,len;
	std::map<std::pair<int,int>,int>Vis;
	
	int Query(int l,int r){
		if(l==1&&r==len)return len;
		std::pair<int,int>res=std::make_pair(l,r);
		if(Vis.find(res)!=Vis.end())return Vis[res];
		int val=query(l-1,r-1);
		Vis[res]=val;return val;
	}
	
	int GetPosZero(int l,int r){
		if(l==r){return l;}
		int mid=(l+r)>>1;
		if(Query(l,mid))return GetPosZero(l,mid);
		else return GetPosZero(mid+1,r);
	}
	
	int GetPosLast(int L,int R,int las){
		if(Query(1,R)>las){
			int l=1,r=L-1,ans=0;
			while(l<=r){
				int mid=(l+r)>>1;
				if(Query(mid,R)>las){
					l=mid+1;ans=mid;
				}else{
					r=mid-1;
				}
			}
			return ans;
		}else{
			int l=R+1,r=len,ans=0;
			while(l<=r){
				int mid=(l+r)>>1;
				if(Query(L,mid)>las){r=mid-1;ans=mid;}
				else l=mid+1;
			}
			return ans;
		}
	}
	
	int a[30010],vis[30010];
	std::vector<int>Ans;
	std::set<int>Pos;
	int Z[30010];
	std::vector<int> work(int n,int flag=0){
		Vis.clear();
		len=n;for(int i=1;i<=len;++i)vis[i]=0;
		if(flag==1){
			a[1]=0;vis[1]=1;Z[1]=1;
			for(int i=2;i<=n;++i)Z[i]=Query(1,i);
			int now=1,r=1,l=1;
			while(now<n){
				int las=now;
				int pos=r;
				while(Z[pos]==las&&pos<=n)++pos;
				
				if(pos<l){
					while(l-1>pos){
						--l;
						Pos.insert(l);
					}
					l=pos;
				}else {
					while(r+1<pos){
						++r;
						Pos.insert(r);
					}
					r=pos;
				}
				vis[pos]=1;a[pos]=las;
				now=Z[pos];
				while(las+1<now){
					++las;
					int pos=*Pos.begin();
					Pos.erase(pos);
					vis[pos]=1;a[pos]=las;
				}
				
			}

			Ans.clear();
			for(int i=1;i<=n;++i)Ans.push_back(a[i]);
			return Ans;			
		}
		int l=GetPosZero(1,n);
		int r=l;int now=1;a[l]=0;vis[l]=1;
		while(now<n){
			int las=now;
			int pos=GetPosLast(l,r,las);
			if(pos<l){
				while(l-1>pos){
					--l;
					Pos.insert(l);
				}
				l=pos;
			}else {
				while(r+1<pos){
					++r;
					Pos.insert(r);
				}
				r=pos;
			}
			vis[pos]=1;a[pos]=las;
			now=Query(l,r);
			while(las+1<now){
				++las;
				int pos=*Pos.begin();
				Pos.erase(pos);
				vis[pos]=1;a[pos]=las;
			}
		}
		Ans.clear();
		for(int i=1;i<=n;++i)Ans.push_back(a[i]);
		return Ans;
	}
}




int TheFlagofTheCase;


void init(int c, int t) {
	if(c==9||c==10)TheFlagofTheCase=1;
}
std::vector<int> perm(int n) {
	return MyCodeWorkUsed::work(n,TheFlagofTheCase);
}

/*
首先要找到 0 的位置，可以考虑直接分治找。
我是可以做到 O(log) 确定一个元素的位置的。
具体的，当我们确定了 [0,r] 元素时，以最小的囊括了所有已知元素的位置的区间
进行询问，判断下一个元素是在这个区间的左边或者右边，确定之后可以直接二分找到位置。
这样做到了 O(log) 的查询。感觉上是有很多分的。


*/