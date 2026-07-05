//QAQ I can get 100 pts but I can't write a function I-O code QAQ

#include<bits/stdc++.h>
#include "perm.h"
#define ll int
using namespace std;
const ll N=50050;

ll n,c,t,Pos[N];

inline void init(ll c,ll t){return;}

vector<ll> perm(ll n){
	
	ll op=0,pos0=0;
	vector<ll> ans(n+2),V;
	set<ll> s,spos;
	bitset<N> vis;
	memset(Pos,0,sizeof Pos);
	
	for(int i=0;i<n;i++){
		
		s.insert(i);
		spos.insert(i);
	}
	
	ll last=0x3f3f3f3f;
	for(int i=1;i<n;i++){
		
		op=query(i,n);
		if(op<last){
			
			vis[i-1]=true;
			ans[i-1]=op;
			Pos[op]=i-1;
			s.erase(op);
			spos.erase(i-1);
		}
		
		last=op;
		
		if(op==0){
			
			pos0=i-1;
			break;
		}
	}
	
	if(!pos0){
		
		pos0=n-1;
		vis[n-1]=true;
		Pos[0]=n-1;
		s.erase(0);
		spos.erase(n-1);
	}
	
	last=0x3f3f3f3f;
	for(int i=n-2;i>=pos0;i--){
		
		op=query(1,i);
		
		if(op<last){
			
			vis[i+1]=true;
			ans[i+1]=op;
			Pos[op]=i+1;
			s.erase(op);
			spos.erase(i+1);
		}
		
		last=op;
	}
	
	ll mnpos=min(Pos[0],Pos[1]),mxpos=max(Pos[0],Pos[1]);
	for(int i=2;i<n;i++){
		
		if(Pos[i]){
			
			mnpos=min(mnpos,Pos[i]);
			mxpos=max(mxpos,Pos[i]);
			continue;
		}
		
		ll l=mnpos,r=mxpos;
		if(l>r) swap(l,r);
		
		if(!l||!r) continue;
		
		auto it=spos.lower_bound(l);
		
		if(it==spos.end()) continue;
		if(*it>r) continue;
		
		ll k=*it;
		vis[k]=true;
		ans[k]=i;
		Pos[i]=k;
		s.erase(i);
		spos.erase(k);
		
		mnpos=min(mnpos,Pos[i]);
		mxpos=max(mxpos,Pos[i]);
	}
	
	for(int i=0;i<n;i++){
		
		if(!ans[i]){
			
			ans[i]=*s.begin();
			s.erase(*s.begin());
		}
		
		V.push_back(ans[i]);
	}
	
	return V;
}
