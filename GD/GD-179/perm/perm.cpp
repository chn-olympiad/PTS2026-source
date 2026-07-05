#include "perm.h"
#include<bits/stdc++.h> 
#define ll long long 
using namespace std ;
const ll N=1e6+10 ;

ll c,t,n ;
ll a[N] ;
vector<int> res ;

ll mk[N] ;

void init(int cc, int tt) {
	c=cc; t=tt ;
    return;
}
void solve1() {
	for(int i=1;i<n;i++) {
		mk[i]=0 ;
	}
	for(int i=0;i<n;i++) a[i]=-1 ; 
	mk[0]=1 ;
	a[0]=0 ;
	ll lst_mex=1 ;
	for(int i=1;i<n;i++) {
		ll val=query(0,i) ;
		if(val>lst_mex) {//important find lst_mex will be filled in next turn ; 
			mk[lst_mex]=1 ;
			a[i]=lst_mex; 
			lst_mex=val ;
		}
	}
	/*
	cout<<"this is first a arr"<<endl ;
	for(int i=0;i<n;i++) {
		cout<<a[i]<<" "; ;
	}
	cout<<endl ;
	*/
	
	vector<ll> vec ;
	for(int i=0;i<n;i++) {
		if(!mk[i]) {
			vec.push_back(i) ;
		}
	}
	for(int i=0;i<n;i++) {
		if(a[i]==-1) {
			a[i]=vec.back() ;
			vec.pop_back() ;
		}
	}
	for(int i=0;i<n;i++) {
		res.push_back(a[i]) ;
	}
}

void solve2() {
	ll pos_z=-1 ;
	if(query(0,0)>0) {
		pos_z=0 ;
	}
	else {
		ll le=0,ri=n-1;
		while(le+1<ri) {
			ll mid=(le+ri)/2 ;
			if(query(0,mid)>0) {
				ri=mid ;
			}
			else le=mid ;
		}
		pos_z=ri ;
	}
	for(int i=0;i<n;i++) a[i]=-1 ;
	a[pos_z]=0  ;
	for(int i=0;i<pos_z;i++) {
		ll val=query(i+1,n-1) ;
		a[i]=val ;
	}
	for(int i=n-1;i>pos_z;i--) {
		ll val=query(0,i-1) ;
		a[i]=val ;
	}
//	cout<<"this is a arr"<<endl ;
//	for(int i=0;i<n;i++) {
//		cout<<a[i]<<" " ;
//	}
//	cout<<endl ;
	for(int i=0;i<n;i++) {
		res.push_back(a[i]) ;
	}
	return ;
}
void solve3() {
//	cout<<"solve3 operate"<<endl ;
	ll pos_z=-1 ;
	if(query(0,0)>0) {
		pos_z=0 ;
	}
	else {
		ll le=0,ri=n-1;
		while(le+1<ri) {
			ll mid=(le+ri)/2 ;
			if(query(0,mid)>0) {
				ri=mid ;
			}
			else le=mid ;
		}
		pos_z=ri ;
	}
	for(int i=0;i<n;i++) a[i]=-1 ;
	a[pos_z]=0  ;
	ll lst_mex=n ;
	for(int i=n-2;i>=pos_z;i--) {
		ll val=query(0,i) ;
		if(val<lst_mex) {
			a[i+1]=val ;
			lst_mex=val ;
		}
	}
	lst_mex=n ;
	for(int i=1;i<=pos_z;i++) {
		ll val=query(i,n-1) ;
		if(val<lst_mex) {
			a[i-1]=val ;
			lst_mex=val ;
		}
	}
//	cout<<"this is prime a arr" <<endl ;
//	for(int i=0;i<n;i++) {
//		cout<<a[i]<<" " ;
//	}
//	cout<<endl ;
	//try but maybe no correct
	for(int i=0;i<n;i++) mk[i]=0 ;
	for(int i=0;i<n;i++) {
		if(a[i]!=-1) {
			mk[a[i]]=1 ;
		}
	}
	vector<ll> vec ;
	for(int i=0;i<n;i++) {
		if(!mk[i]) {
			vec.push_back(i) ;
		}
	}
	for(int i=0;i<n;i++) {
		if(a[i]==-1) {
			a[i]=vec.back() ;
			vec.pop_back() ;
		}
	}
//	for(int i=0;i<n;i++) {
//		cout<<a[i]<<" " ;
//	}
//	cout<<endl ;
	for(int i=0;i<n;i++) {
		res.push_back(a[i]) ;
	}
	return ;
}

vector<int> perm(int nn) {
	n=nn ;
    res.clear() ;
    //case1 
    if(c>=9&&c<=10) {
    	solve1() ;
	}
	if(c>=11&&c<=12) {
		solve2() ;
	}
	if(c>=1&&c<=3) {
		solve3() ;
	}
    return res;
}
/*

1 1
6
1 2 0 4 3 5

1 1 
10 
8 6 4 7 0 1 3 2 5 9

9 1
6
0 1 5 2 3 4

11 1 
6
4 3 2 0 1 5 

11 1 
9 
8 6 4 2 0 1 3 5 7


9 1 
9
0 1 8 5 6 2 3 4 7
*/

