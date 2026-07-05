#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int inf = 0x3f3f3f3f3f3f3f3f; 

int OPT = 3;
void init(int c, int t){
	if(11 <= c && c <= 12){
		OPT = 2;
	}
	if(1 <= c && c <= 3){
		OPT = 1;
	}
	return;
}

std::vector<int> perm(int n){
	if(OPT==2){
		vector<int> merry(n);
		int l = inf, r = 0;
		for(int i = 0; i <= n-1; i++){
			if(query(i, i) != 0){
				merry[i] = 0;
				l = min(l, i);
				r = max(r, i);
			}
		}
		int cnt = 1;
		while(cnt <= n-1){
			if(query(l, n-1) > cnt){
				merry[r+1] = cnt;
				r++;
			}
			else {
				merry[l-1] = cnt;
				l--;
			}
			cnt++;
		}
		return merry;
	}
	
	if(OPT==3){
		int zero = 0;
		int one = 0;
		for(int i = 0; i <= n-1; i++){
			if(query(i, i) != 0){
				zero = i;
			}
		}
		if(query(zero, n-1) != 1){
			for(int i = n-2; i >= zero; i--){
				if(query(zero, i) == 1){
					one = i+1;
				}
			}
		}
		else {
			for(int i = 1; i <= zero; i++){
				if(query(i, zero) == 1){
					one = i-1;
				}
			}
		}
		int l = min(zero, one), r = max(zero, one);
		int M = query(l, r);
		int L = query(0, r);
		int R = query(l, R);
		vector<int> merry(n);
		merry[zero] = 0, merry[one] = 1;
		set<int> umy;
		for(int i = 0; i <= n-1; i++){
			if(i == 0 || i == 1) continue;
			umy.insert(i);
		}
		if(L == M){
			merry[r+1] = M;
			umy.erase(umy.find(M));
			merry[l-1] = R;			
			umy.erase(umy.find(R));
			for(int i = r+2; i <= n-1; i++){
				merry[i] = *umy.begin();
				umy.erase(umy.begin());
			}
			for(int i = 0; i <= l-2; i++){
				merry[i] = *umy.begin();
				umy.erase(umy.begin());
			}
		}
		else {
			merry[l-1] = M;
			umy.erase(umy.find(M));
			merry[r+1] = R;			
			umy.erase(umy.find(R));
			for(int i = 0; i <= l-2; i++){
				merry[i] = *umy.begin();
				umy.erase(umy.begin());
			}
			for(int i = r+2; i <= n-1; i++){
				merry[i] = *umy.begin();
				umy.erase(umy.begin());
			}
		}
		return merry;
	}
	
	vector<vector<int> > umy(n+5, vector<int>(n+5));
	int zero = 0;
	for(int i = 0; i <= n-1; i++){
		for(int j = i; j <= n-1; j++){
			umy[i][j] = query(i, j);
			if(i == j && umy[i][j] != 0){
				zero = i;
			} 
		}
	}
	vector<int> P;
	for(int i = 0; i <= n-1; i++){
		P.push_back(i);
	}
	do{
		for(int i = 0; i <= n-1; i++){
			if(P[i] == 0 && i != zero) goto work;
		}
		for(int i = 0; i <= n-1; i++){
			set<int> ruru;
			for(int j = 0; j <= n; j++){
				ruru.insert(j);
			}
			for(int j = i; j <= n-1; j++){
				ruru.erase(ruru.find(P[j]));
				if(*ruru.begin() != umy[i][j]){
					goto work;
				}
			}
		}
		return P;
		work:;
	} while(next_permutation(P.begin(), P.end()));
	return P;
}





