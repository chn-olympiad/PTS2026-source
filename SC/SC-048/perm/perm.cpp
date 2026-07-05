#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int query(int l,int r);
int my_query(int l,int r){
	return query(l-1,r-1);
}
void init(int c,int t){
	
}
const int N=3e4+5;
int ans[N],_n;
queue<int> pos_place;
bool seed;
void ext(int l,int r,int val,int op,int check_val){
//	printf("=%d %d %d %d\n",l,r,val,op);
//	for(int i=1;i<=_n;i++) printf("%d ",ans[i]);printf("+\n");
	if(l==1&&r==_n) return;
	if(op<0){
		if(seed^=1){
			int tmp=0;
			if(l!=1&&(tmp=my_query(1,r))!=val) ext(l,r,val,0,tmp);
			else ext(l,r,val,1,-1);
			return;
		}
		else{
	//		printf("+\n");
			int tmp=0;
			if(r!=_n&&(tmp=my_query(l,_n))!=val) ext(l,r,val,1,tmp);
			else ext(l,r,val,0,-1);
			return;
		}
	}
	
	if(op==0){
		int tmp=0;
		while(l>1&&(tmp=my_query(l-1,r))==val) pos_place.push(--l);
		ans[--l]=val++;
		while(val<tmp) ans[pos_place.front()]=val++,pos_place.pop();
		if(check_val!=-1){
			if(check_val>tmp) ext(l,r,tmp,0,check_val);
			else ext(l,r,tmp,1,-1);
		}
		else ext(l,r,tmp,-2,-1);
	}
	else{
		int tmp=0;
		while(r<_n&&(tmp=my_query(l,r+1))==val) pos_place.push(++r);
		ans[++r]=val++;
		while(val<tmp) ans[pos_place.front()]=val++,pos_place.pop();
//			printf("?%d\n",check_val>tmp);
		if(check_val!=-1){
			if(check_val>tmp) ext(l,r,tmp,1,check_val);
			else ext(l,r,tmp,0,-1);
		}
		else ext(l,r,tmp,-1,-1);
	}
}
vector<int> perm(int n){
	_n=n;
	
	for(int i=1;i<=n;i++) ans[i]=0;
	
	int _l=1,_r=n;
	while(_l<_r){
		int mid=_l+_r>>1;
		if(my_query(1,mid)==0) _l=mid+1;
		else _r=mid;
	}
	ext(_l,_l,1,-1,-1);
	
	vector<int> s;
	for(int i=1;i<=n;i++) s.push_back(ans[i]);
	return s;
}