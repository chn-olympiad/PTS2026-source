#include "perm.h"
#include<cstring>
#include<iostream>
using std::vector;
using namespace std;
const int N = 3e4 + 5;
void init(int c,int t){
	return ;
}
inline int Dol(int a,int b,int wa,int n){
	int r = a - 1;
	int l = 0;
	if(r < l)  return -1;
	int res = -1;
	while(l <= r){
		int mid = l + r >> 1;
		if(query(mid,b) > wa){
			l = mid + 1;
			res = mid;
		}
		else   r = mid - 1;
	}
	return res;
}
bool in[N];
vector<int> C[N];
inline void Dfs(int ceng,bool& ifs,int k,vector<int>& ans){
	if(ifs)   return ;
	if(ceng == k + 1){
		ifs = 1;
		return ;
	}
	for(int i = 1;i < C[ceng].size();i ++){
		if(!in[C[ceng][i]]){
			ans[C[ceng][i]] = C[ceng][0];
			in[C[ceng][i]] = 1;
			Dfs(ceng + 1,ifs,k,ans);
			if(ifs)   return ;
			in[C[ceng][i]] = 0;
		}
	}
}
inline int Dor(int a,int b,int wa,int n){
	int l = b + 1;
	int r = n - 1;
	if(l > r)   return -1;
	int res = -1;
	while(l <= r){
		int mid = l + r >> 1;
		if(query(a,mid) > wa){
			r = mid - 1;
			res = mid;
		}
		else l = mid + 1;
	}
	return res;
}
int bl[N * 2 + 5];
vector<int> perm(int n){
	memset(bl,0,sizeof(bl));
	memset(in,0,sizeof(in));
	int idx = 0;
	int rt = 0;
	vector<int> ans(N + 5);
	int l = 0,r = n - 1,res;
	while(l <= r){
		int mid = l + r >> 1;
		if(query(l,mid) > 0){
			r = mid - 1;
			res = mid;
		}
		else l = mid + 1;
	}
	ans[res] = 0;
	int knowl = res,knowr = res;
	bl[res + N] = n;
	for(int i = 1;i < n;i ++){
		int pos = -1;
		if(query(knowl,knowr) > i){
			C[++rt].push_back(i);
			for(int j = knowl;j <= knowr;j ++){
				if(bl[j + N])  continue;
				C[rt].push_back(j);
			}
		}
		else if((pos = Dol(knowl,knowr,i,n)) != -1){
			ans[pos] = i;
			knowl = pos;
			bl[pos + N] = n;
		}
		else if((pos = Dor(knowl,knowr,i,n)) != -1){
			ans[pos] = i;
			knowr = pos;
			bl[pos + N] = n;
		}
	}
	bool k = 0;
	Dfs(1,k,rt,ans);
	for(int i = 1;i <= rt;i ++){
		C[i].clear();
	}
	vector<int> tmp;
	for(int i = 0;i < n;i ++)  {tmp.push_back(ans[i]);}
	return tmp;
}
/*
0 2
6
2 3 5 4 1 0
3
0 1 2
*/