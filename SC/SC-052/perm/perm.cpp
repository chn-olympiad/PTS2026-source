#include "perm.h"
#include<bits/stdc++.h>
#define ll int

ll p0;
ll pos[30005];
ll pr[30005];
bool vis[30005];
ll qv1;
ll _c,_t;
ll _n;
void goleft(){
	ll tgt=query(p0,_n-1);
	ll cur=p0;
	ll qprev=0;
	while(tgt!=_n){
		--cur;
		ll gt;
		if(cur!=0)gt=query(cur,_n-1);
		else gt=_n;
		if(gt!=tgt){
			pos[tgt]=cur;
			vis[tgt]=1;
			pr[tgt]=qprev;
			qprev=tgt;
			tgt=gt;
		}
	}
}
void backleft(){//gotoleftandfind0
	ll cur=_n-1;
	ll lst=_n;
	ll qprev=_n;
	pos[_n]=_n;
	while(lst!=0){
		cur--;
		ll gt;
		if(cur!=-1){
			gt=query(0,cur);
		}
		else gt=0;
		if(gt!=lst){
			lst=gt;
			pos[gt]=cur+1;
			vis[gt]=1;
			pr[qprev]=gt;
			qprev=gt;
		}
	}
	p0=cur+1;
}
std::vector<ll> em;
std::vector<int> ans;
void fl(){//fill
	for(ll i=1;i<_n;i++){
		if(vis[i]){
			for(ll j=std::min(pos[i],pos[pr[i]])+1;j<std::max(pos[i],pos[pr[i]]);j++){
				em.push_back(j);
			}	
		}
	}
	ll jk=0;
	for(ll i=0;i<_n;i++){
		ans.push_back(0);
		if(!vis[i]){
			pos[i]=em[jk];
			jk++;	
		}
	}
	for(ll i=0;i<_n;i++){
		ans[pos[i]]=i;
	}
}
void init(int c, int t) {
	c=_c;
	t=_t;
    return;
}
std::vector<int> perm(int n) {
    _n=n;
    qv1=-1;
    p0=-1;
    for(ll i=0;i<=n;i++){
    	vis[i]=0;
	}
	em.clear();
	ans.clear();
	backleft();
	goleft();
	fl();
	return ans;
}