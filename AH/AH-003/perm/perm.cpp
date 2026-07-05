#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ull unsigned long long
#define pb push_back
#define mkp make_pair
#define pii pair<int,int>
#define fi first
#define se second
#define chkmin(a,b) a=min(a,b)
#define chkmax(a,b) a=max(a,b)
using namespace std;
const int N=3e4+5;
int pre[N],suf[N],pos,rn;
void init(int Testid,int T){
	return ;
}
int Query(int l,int r){
	if(l==1 && r==rn)return rn;
	return query(l-1,r-1);
}
vector<int> ans;
bool ck[N],rep[N];
int np[N];
void repo(int p,int v){np[v]=p,rep[v]=1; ck[p]=1; ans[p-1]=v;}
int vl[N],vr[N];
priority_queue<pii,vector<pii>,greater<pii> > P,Q;

vector<int> perm(int n){
	rn=n;
	memset(ck,0,sizeof ck),memset(rep,0,sizeof rep),memset(np,0,sizeof np);
	memset(pre,0,sizeof pre),memset(suf,0,sizeof suf);
	pos=0;
	for(int i=1;i<=n;i++){
		suf[i]=Query(i,n);
		if(suf[i]==0){pos=i-1; break;}
	}
	if(!pos)pos=n;
	for(int i=pos;i<=n;i++)
		pre[i]=Query(1,i);
	ans.resize(n);
	for(int i=0;i<n;i++)ans[i]=0;
	repo(pos,0);
	for(int i=0;i<n;i++)vl[i]=1,vr[i]=n;
	for(int i=pos+1;i<=n;i++){
		if(pre[i]!=pre[i-1])repo(i,pre[i-1]);
	}
	for(int i=pos-1;i;i--){
		if(suf[i]!=suf[i+1])repo(i,suf[i+1]);
	}
	vl[0]=pos,vr[0]=pos;
	for(int i=1;i< n;i++){
		vl[i]=vl[i-1],vr[i]=vr[i-1];
		if(!rep[i])P.push(mkp(vl[i],i));
		else{
			chkmin(vl[i],np[i]);
			chkmax(vr[i],np[i]);
		}
	}
	for(int i=1;i<=n;i++){
		while(!P.empty() && P.top().fi<=i){
			int v=P.top().se; P.pop();
			Q.push(mkp(vr[v],v));
		}
		if(!ck[i]){
			int v=Q.top().se; Q.pop();
			repo(i,v);
		}
	}
	return ans;
}
