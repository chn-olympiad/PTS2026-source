#include<bits/stdc++.h>
#include "perm.h"
const int N = 3e4+10,M = 13;
int c,t,ans[M][M];
bool vis[M],visit[N];
void init(int _c, int _t){c = _c,t = _t;}
struct ufs{
	int f[N],n;
	inline void setn(int _n){
		n = _n;
		for(int i = 0;i <= n;++i) f[i] = i;
	}inline int find(int x){return f[x] == x ? x : f[x] = find(f[x]);}
}Furina;
std::vector<int> perm(int n){
	if(1 <= c && c <= 3){
		for(int i = 0;i < n;++i){
			for(int j = i;j < n;++j) ans[i][j] = query(i,j);
		}std::vector<int>arr;
		for(int i = 0;i < n;++i) arr.push_back(i);
		do{
			bool flag = 1;
			for(int i = 0;flag && i < n;++i){
				for(int j = 0;j < n;++j) vis[j] = 0;
				int Mex = 0;
				for(int j = i;flag && j < n;++j){
					vis[arr[j]] = 1;
					while(vis[Mex]) Mex++;
					if(Mex != ans[i][j]) flag = 0;
				}
			}if(flag) return arr;
		}while(next_permutation(arr.begin(),arr.end()));
	}if(9 <= c && c <= 10){
		std::vector<int>A(n,-1);
		for(int i = 0;i < n;++i) visit[i] = 0;
		A[0] = 0;int Mex = 1;visit[0] = 1;
		Furina.setn(n);Furina.f[1] = 0;
		for(int i = 1;i < n;++i){
			int nex = query(0,i);
			for(int j = Mex,k = i;j < nex;++j){
				k = Furina.find(k + 1) - 1;
				A[k] = j;visit[j] = 1;
				Furina.f[k + 1] = k;
			}Mex = nex;
		}for(int i = 0,person = 0;i < n;++i){
			if(A[i] == -1){
				while(visit[person]) ++person;
				A[i] = person;
			}
		}return A;
	}if(11 <= c && c <= 12){
		int pos = 1;
		for(int i = 20;i >= 0;--i){
			int l = pos,r = l + (1ll << i) - 1;
			if(r < n){
				int Q = query(l,r);
				if(Q == 0) pos = r + 1;
			}
		}if(pos > 1 && query(pos-1,pos) == 2){
			std::vector<int>A(n,0);
			A[pos] = 0;A[pos-1] = 1;
			int Mex = 2,L = pos - 2,R = pos;
			for(;L >= 0;--L){
				int nex = query(L,R);
				while(Mex == nex){
					A[++R] = (Mex++);
					nex = query(L,R);
				}A[L] = (Mex++);
			}for(int i = R + 1;i < n;++i) A[i] = (Mex++);
			return A;
		}else{
			std::vector<int>A(n,0);
			A[pos] = 0;A[pos+1] = 1;
			int Mex = 2,L = pos,R = pos + 2;
			for(;R < n;++R){
				int nex = query(L,R);
				while(Mex == nex){
					A[--L] = (Mex++);
					nex = query(L,R);
				}A[R] = (Mex++);
			}for(int i = L - 1;i >= 0;--i) A[i] = (Mex++);
			return A;
		}
	}std::mt19937 rnd(time(0));
	std::vector<std::pair<int,int>>A;
	for(int i = 0;i < n;++i) A.emplace_back(std::make_pair(rnd(),i));
	std::vector<int>ans;
	for(std::pair<int,int> &e : A) ans.emplace_back(e.second);
	return ans;
}