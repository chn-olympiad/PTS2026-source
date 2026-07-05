#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 40040;
void init(int c , int t){
	return;
}
pair <int , int> k[MAXN]; //k[i]表示i所处的范围
int l[MAXN] , r[MAXN];
set <int> st;
vector <int> res;
vector <int> perm(int n){
	res.clear() , st.clear();
	res.resize(n);
	for(int i = 0 ; i < n ; i++) k[i] = {0 , n - 1} , st.insert(i);
	int pos = n - 1; //pos为0的位置
	l[n - 1] = n;
	while(pos){
		l[pos - 1] = query(0 , pos - 1);
		if(!l[pos - 1]) break; 
		pos--;
	}
	k[0] = {pos , pos};

	r[0] = n;
	for(int i = 1 ; i <= pos ; i++) r[i] = query(i , n - 1);

	int lst = 0;
	for(int i = pos ; i <= n - 1 ; i++){
		if(l[i] != lst){
			for(int j = lst ; j < l[i] ; j++) k[j].second = min(k[j].second , i);
			k[lst] = {i , i};
		}
		lst = l[i];
	}

	lst = 0;
	for(int i = pos ; i >= 0 ; i--){
		if(r[i] != lst){
			for(int j = lst ; j < r[i] ; j++) k[j].first = max(k[j].first , i);
			k[lst] = {i , i};
		}
		lst = r[i];
	}

	for(int i = 0 ; i < n ; i++){
		auto now = st.lower_bound(k[i].first);
		res[*now] = i;
		st.erase(now);
	}
	return res;
}


/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/