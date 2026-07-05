//~ #include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
#include<set>
#include<unordered_map>
#include "perm.h"
using namespace std;
//~ #define debug
constexpr const int N=3e4;
int c,n;
void init(int c,int t){
	::c=c;
}
namespace Subtask1{
	int ask(std::vector<int> w) {
		std::vector<int> s(n);
		for (int x: w) s[x] = 1;
		for (int i = 0; i < n; i++)
			if (!s[i])
				return i;
		return n;
	}
	vector<int>perm(int n){
		vector<int>ans(n);
		for(int i=0;i<n;i++){
			ans[i]=i;
		}
		vector<vector<int>>q(n);
		for(int l=0;l<n;l++){
			q[l].resize(n);
			for(int r=l;r<n;r++){
				q[l][r]=query(l,r);
			}
		}
		do{
			bool flag=true;
			for(int l=0;l<n;l++){
				vector<int>pl;
				for(int r=l;r<n;r++){
					pl.push_back(ans[r]);
					if(ask(pl)!=q[l][r]){
						flag=false;
						break;
					}
				}
			}
			if(flag){
				return ans;
			}
		}while(next_permutation(ans.begin(),ans.end()));
		return ans;
	}
/*
0 1
6
4 2 3 5 0 1
*/
}
namespace Subtask2{
	vector<int>perm(int n){
		vector<int>ans(n),q(n);
		set<int>s;
		for(int i=0;i<n;i++){
			q[i]=query(0,i);
		}
		for(int i=1;i<n;i++){
			s.insert(i);
		}
		for(int i=1;i<n;i++){
			if(q[i]>q[i-1]){
				ans[i]=q[i-1];
				s.erase(ans[i]);
			}
		}
		for(int i=1;i<n;i++){
			if(!ans[i]){
				ans[i]=*s.begin();
				s.erase(s.begin());
			}
		}
		return ans;
	}
/*
9 1
6
0 4 2 3 5 1
*/
}
namespace Subtask3{
	vector<int>perm(int n){
		vector<int>ans(n);
		set<int>space;
		for(int i=0;i<n;i++){
			space.insert(i);
		}
		unordered_map<int,int>q[N+1];
		int pos0,pos1;
		int L=0,R=n-1;
		while(L<=R){
			int mid=L+R>>1;
			if(!q[0].count(mid)){
				q[0][mid]=query(0,mid);
			}
			if(q[0][mid]>0){
				R=mid-1;
			}else{
				L=mid+1;
				pos0=L;
			}
		}
		ans[pos0]=0;
		space.erase(pos0);
		L=0,R=pos0-1,pos1=-1;
		while(L<=R){
			int mid=L+R>>1;
			if(!q[mid].count(pos0)){
				q[mid][pos0]=query(mid,pos0);
			}
			if(q[mid][pos0]>1){
				pos1=mid;
				L=mid+1;
			}else{
				R=mid-1;
			}
		}
		if(pos1==-1){
			L=pos0+1,R=n-1;
			while(L<=R){
				int mid=L+R>>1;
				if(!q[pos0].count(mid)){
					q[pos0][mid]=query(pos0,mid);
				}
				if(q[pos0][mid]>1){
					pos1=mid;
					R=mid-1;
				}else{
					L=mid+1;
				}
			}
		}
		ans[pos1]=1;
		space.erase(pos1);
		int l=min(pos0,pos1),r=max(pos0,pos1);
		int x;
		vector<pair<int,int>>f(n);
		for(x=2;x<n;x++){
			if(!q[l].count(r)){
				q[l][r]=query(l,r);
			}
			if(q[l][r]>x){
				f[x]={l,r};
				continue;
			}
			int L=0,R=l-1,pl=-1;
			while(L<=R){
				int mid=L+R>>1;
				if(!q[mid].count(r)){
					q[mid][r]=query(mid,r);
				}
				if(q[mid][r]>x){
					L=mid+1;
					pl=mid;
				}else{
					R=mid-1;
				}
			}
			if(pl!=-1){
				l=pl;
				ans[pl]=x;
				space.erase(pl);
				continue;
			}
			L=r+1,R=n-1,pl=-1;
			while(L<=R){
				int mid=L+R>>1;
				if(!q[l].count(mid)){
					q[l][mid]=query(l,mid);
				}
				if(q[l][mid]>x){
					R=mid-1;
					pl=mid;
				}else{
					L=mid+1;
				}
			}
			if(pl!=-1){
				r=pl;
				ans[pl]=x;
				space.erase(pl);
				continue;
			}
		}
		for(int x=2;x<n;x++){
			auto [l,r]=f[x];
			if(l<r){
				auto p=space.lower_bound(l);
				ans[*p]=x;
				space.erase(p);
			}
		}
		return ans;
	}
/*
0 1
100
80 79 50 5 83 91 39 28 85 95 30 59 35 18 55 0 15 68 9 4 48 81 14 75 89 23 37 19 52 57 40 62 38 51 13 54 71 76 12 60 44 25 24 78 21 97 8 43 67 45 11 2 32 46 36 6 58 47 3 53 20 99 88 66 42 10 87 49 73 65 93 41 29 72 98 16 84 17 90 31 92 27 63 74 70 69 82 34 22 33 56 1 77 96 61 26 7 86 94 64
*/
}
vector<int>perm(int n){
	::n=n;
	if(c<=3){
		return Subtask1::perm(n);
	}else if(9<=c&&c<=10){
		return Subtask2::perm(n);
	}else{
		return Subtask3::perm(n);
	}
}
