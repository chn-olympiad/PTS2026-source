#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
void init(int c,int t){}
vector<int>p[300005];
bool b[300005];
vector<int>perm(int n){
	vector<int>ans;
	ans.assign(n,0),memset(b,0,sizeof b);
	fo(i,0,n-1)p[i].clear();
	int mex=n,pos;
	fd(i,n-2,0){
		int q=query(0,i);
		if(!q){pos=i+1;break;}
		if(q^mex)b[ans[i+1]=mex=q]=1;
		else p[mex].pb(i+1);
	}
	mex=n;
	fo(i,1,pos){
		int q=query(i,n-1);
		if(q^mex)b[ans[i-1]=mex=q]=1;
		else p[mex].pb(i-1);
	}
	vector<int>tmp;
	fd(i,n-1,1)if(!b[i])tmp.pb(i);
	fo(i,1,n-1)for(int j:p[i])ans[j]=tmp.back(),tmp.pop_back();
	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

*/
