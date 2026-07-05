#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t){
	C=c;
}
const int N=30005;
set<int>S;
std::vector<int> perm(int n){
	std::vector<int>a;
	for(int i=0;i<n;++i)a.push_back(0);
	int L=0,R=n-1;
	if(C==9||C==10)R=0;
	while(L<R){
		int mid=(L+R)>>1;
		if(query(L,mid)>0)R=mid;
		else L=mid+1;
	}
	if(C==13||C==14){
		for(int i=1;L>0||R<n-1;){
			bool cm;
			if(L==0)cm=1;
			else if(R==n-1)cm=0;
			else{
				if(query(0,R)<=i)cm=1;
				else cm=0;
			}
			if(cm){
				int l=R+1,r=n-1;
				while(l<r){
					int mid=(l+r)>>1;
					if(query(L,mid)>i)r=mid;
					else l=mid+1;
				}
				for(int j=R+1;j<l;++j)S.insert(j);
				R=l;
				a[R]=i;
			}
			else{
				int l=0,r=L-1;
				while(l<r){
					int mid=(l+r+1)>>1;
					if(query(mid,R)>i)l=mid;
					else r=mid-1;
				}
				for(int j=l+1;j<L;++j)S.insert(j);
				L=l;
				a[L]=i;
			}
			int j=query(L,R);
			for(int k=i+1;k<j;++k){
				int xp=*S.begin();
				a[xp]=k;
				S.erase(S.begin());
			}
			i=j;
		}
		return a;
	}
	for(int i=1;L>0||R<n-1;){
		int j;
		bool cm;
		if(L==0)cm=1;
		else if(R==n-1)cm=0;
		else{
			if(query(0,R)<=i)cm=1;
			else cm=0;
		}
		if(cm){
			++R;
			while(1){
				j=query(L,R);
				if(j!=i)break;
				S.insert(R);
				++R;
			}
			a[R]=i;
		}
		else{
			--L;
			while(1){
				j=query(L,R);
				if(j!=i)break;
				S.insert(L);
				--L;
			}
			a[L]=i;
		}
		for(int k=i+1;k<j;++k){
			int xp=*S.begin();
			a[xp]=k;
			S.erase(S.begin());
		}
		i=j;
	}
	return a;
}
