#include <bits/stdc++.h>
#include "perm.h"
#define maxn 30010
using namespace std;
int tp;
void init(int c,int t){
	tp = c;
	return ;
}
int t[maxn];
int ans[12][12];
//红温了，10:13,终于会搞交互库了 
//c,11:03 T1 11-12 10pts
//666,11:37 9-10 20pts,太 man 了
//不到n^2 *n!能过不 ,小卡了一下，11:55 35pts
//想到一种猎奇做法，他好像是波浪形的东西，把每段单调区间分开做类似于性质B，不到对不对，也不想写了 
//坏了，好像有点错，算了先打暴力 ，家废了 
vector <int> perm(int n){
	vector <int> v(n);
	for(int i = 0;i < n;i++){
		t[i] = 0;
	}
	for(int i = 0;i < n;i++){
		v[i] = -1;
	}
    if(tp >= 11 && tp <= 12){
    	int pre = n,tot = 0;
    	for(int i = 0;i < n;i++){
    		if(i == n - 1){
    			v[i] = 0; 
    			t[0]++;
    			tot = n - 1;
    			break;
			}
    		int x = query(i + 1,n - 1);
    		t[x]++;
    		if(x < pre){
    			v[i] = x;
			}else{
				tot = i - 1;
				break;
			}
			pre = x;
		}
		pre = n;
		for(int i = n - 1;i > tot + 1;i--){
			int x = query(0,i - 1);
			if(x < pre){
				v[i] = x;
				t[x]++;
			}else{
				break;
			}
			pre = x;
		}
		for(int i = 0;i < n;i++){
			if(!t[i]){
				v[tot + 1] = i;
				break;
			}
		}
		return v;
	}else if(tp >= 9 && tp <= 10){
		set <int> s;
		for(int i = 1;i < n;i++){
			s.insert(i);
		}
		int pre = 1;
		v[0] = 0;
		int tot = 0;
		for(int i = 1;i < n;i++){
			int x = query(0,i);
			if(pre < x){
				v[i] = pre;
				s.erase(i);
				for(int j = pre + 1;j < x;j++){
					v[*s.begin()] = j;
					s.erase(s.begin());
				}
			}
			pre = x;
		}
		return v;
	}else if(tp >= 1 && tp <= 3){
		for(int i = 0;i < n;i++){
			v[i] = i;
		}
		for(int i = 0;i < n;i++){
			for(int j = i;j < n;j++){
				ans[i][j] = query(i,j);
			}
		}
		int p = -1;
		for(int i = 0;i < n;i++){
			if(ans[i][i] == 1){
				p = i;
			}
		} 
		do{
			if(v[p] != 0){
				continue;
			}
			bool b = true;
			for(int i = 0;i < n;i++){
				for(int j = 0;j < n;j++){
					t[j] = 0;
				}
				int now = 0;
				for(int j = i;j < n;j++){
					t[v[j]]++;
					while(t[now]){
						now++;
					}
					if(ans[i][j] != now){
						b = false;
					}
				}
			}
			if(b){
				return v;
			}
		}while(next_permutation(v.begin(),v.end()));
	} 
}
