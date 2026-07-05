#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int flag = 1;
void init(int c , int t){
	if(c >= 11 && c <= 12) flag = -1;
    return;
}
int a[100005];
queue<int> q;
vector<int> vec;
vector<int> perm(int n){
	if(flag == -1){
		int l = 1 , r = n;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(query(0 , mid - 1) == 0) l = mid + 1;
			else r = mid - 1;
		}
		memset(a , -1 , sizeof a);
		l = l , r = l;
		a[l] = 0;
		for(int i = 1 ; i < n ; i++){
			if(l > 1 && query(l - 2 , r - 1) > i){
				a[l - 1] = i;
				l--;
			}
			else{
				a[r + 1] = i;
				r++;
			}
		}
		vec.clear();
		for(int i = 1 ; i <= n ; i++) vec.push_back(a[i]);
		return vec; 
	} 
	int l = 1 , r = n , cnt = 0;
	while(l <= r){
		int mid = (l + r) >> 1;
		if(query(0 , mid - 1) == 0) l = mid + 1;
		else r = mid - 1;
	}
	memset(a , -1 , sizeof a);
	while(!q.empty()) q.pop();
	a[l] = 0;
	l = l , r = l;
	for(int i = 1 ; i < n ; i++){
		if(query(l - 1 , r - 1) > i){
			a[q.front()] = i;
			q.pop();
			continue;
		}
		int ll = 1 , rr = l - 1 , id = -1;
		while(ll <= rr){
			int mid = (ll + rr) >> 1;
			if(query(mid - 1 , r - 1) > i){
				id = mid;
				ll = mid + 1; 
			}
			else rr = mid - 1;
		}
		if(id != -1){
			for(int j = id + 1 ; j < l ; j++){
				if(a[j] == -1) q.push(j);
			}
			a[id] = i;
			l = id;
			
			continue;
		}
		ll = r + 1 , rr = n;
		while(ll <= rr){
			int mid = (ll + rr) >> 1;
			if(query(l - 1 , mid - 1) > i){
				id = mid;
				rr = mid - 1;
			}
			else ll = mid + 1;
		}
		if(id != -1){
			for(int j = r + 1 ; j < id ; j++){
				if(a[j] == -1) q.push(j);
			}
			a[id] = i;
			r = id;
			continue;
		}
	}
	vec.clear();
	for(int i = 1 ; i <= n ; i++) vec.push_back(a[i]);
    return vec;
}
