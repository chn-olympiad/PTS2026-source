#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 105, MAXNN = 3e4 + 10;
int re[MAXN][MAXN];
int ans[MAXN], res[MAXN];
int po[MAXNN];
int C, T;
void init(int c, int t) {
	C = c, T = t;	
    return;
}
vector<int> perm(int n) {
	if(C >= 0 && C <= 3){
		memset(re, 0, sizeof(re));
		memset(ans, 0, sizeof(ans));
		memset(res, 0, sizeof(res));
		for(int i = 0; i < n; i++)
			for(int j = i; j < n; j++)
				re[i][j] = query(i, j);
		for(int i = 1; i <= n; i++)
			ans[i] = i;
		do{
			for(int i = 0; i < n; i++)
				res[i] = ans[i + 1] - 1;
			bool fg = 1;
			for(int i = 0; i < n; i++){
				set <int> st;
				for(int j = 0; j < n; j++)
					st.insert(res[j]);
				for(int j = i; j < n; j++){
					st.erase(st.find(res[j]));
					if(st.empty())
						continue;
					if(*(st.begin()) != re[i][j])
						fg = 0;
				}
			}
			if(fg == 1){
				vector<int> rt;
				for(int i = 0; i < n; i++)
					rt.push_back(res[i]);
				return rt;
			}
		}while(next_permutation(ans + 1, ans + n + 1));
	}
	if(C == 9 || C == 10){
		memset(po, 0, sizeof(po));
		for(int i = 1; i < n; i++)
			po[i] = query(0, i);
		multiset <int> S;
		set <int> st;
		for(int i = 1; i < n; i++)
			S.insert(po[i]);
		for(int i = 1; i < n; i++)
			st.insert(i);
		for(int i = 1; i < n; i++)
			if(st.find(po[i]) != st.end())
				st.erase(st.find(po[i]));
		vector<int> rt;
		rt.push_back(0);
		for(int i = 1; i < n; i++){
			rt.push_back(*(st.begin()));
			st.erase(st.begin());
			S.erase(S.find(po[i]));
			if(S.find(po[i]) == S.end())
				st.insert(po[i]);
		}
		return rt;
	}
	if(C == 11 || C == 12){
		memset(po, 0, sizeof(po));
		int L = 0, R = n - 1;
		while(L < R){
			int mid = (L + R) >> 1, le = query(L, mid);
			if(le == 0)
				L = mid + 1;
			else
				R = mid;
		}
		int len = 0;
		po[L] = 0;
		while(L >= 0 && R < n){
			if(len == n - 1)
				break;
			len++;
			if(L == 0)
				po[++R] = len;
			else if(R == n - 1)
				po[--L] = len;
			else{
				int le = query(L - 1, R);
				if(le > len)
					po[--L] = len;
				else
					po[++R] = len;
			}
		}
		vector<int> rt;
		for(int i = 0; i < n; i++)
			rt.push_back(po[i]);
		return rt;
	}
}
