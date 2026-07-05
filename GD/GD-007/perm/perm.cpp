#include<bits/stdc++.h>
#include"perm.h"
//#include"grader.cpp"
using namespace std;
#define ll long long
const int MAXN=3e4+5;
void init(int c,int t){}
int pre[MAXN],suf[MAXN],p[MAXN],n;
bool vis[MAXN];
// pre[i] min of 0~i
vector<int> perm(int N){
	n=N;
	for(int i=0;i<n;i++) pre[i]=suf[i]=vis[i]=0,p[i]=-1;
	for(int i=0;i<n;i++){
		pre[i]=(i==n-1?0:query(i+1,n-1));
		// query for pre[i]
		if(i==0||pre[i]!=pre[i-1]) p[i]=pre[i];
		if(pre[i]==0) break;
	}
	for(int i=n-1;i>=0;i--){
		if(p[i]==0) break;
		suf[i]=(i==0?0:query(0,i-1));
		// query for suf[i]
		if(i==n-1||suf[i]!=suf[i+1]) p[i]=suf[i];
	}
	vector<int> val;
	vector<array<int,2>> pos;
	for(int i=0;i<n;i++){
		if(p[i]>=0) vis[p[i]]=true;
		else pos.push_back({max(pre[i],suf[i]),i});
	}
	for(int i=0;i<n;i++) if(!vis[i]) val.push_back(i);
	sort(val.begin(),val.end());
	sort(pos.begin(),pos.end());
	for(int i=0;i<val.size();i++) p[pos[i][1]]=val[i];
	vector<int> ans(n);
	for(int i=0;i<n;i++) ans[i]=p[i];
	return ans;
}
