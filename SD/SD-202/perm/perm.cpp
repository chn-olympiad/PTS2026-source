#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int pre[N],suf[N],a[N],lim[N],pos[N],ct; bool vis[N];
bool cmp(int i,int j) {return lim[i]<lim[j];}
void init(int c, int t) {return;}
vector<int> perm(int n)
{
	for(int i=0;i<n;i++) pre[i]=suf[i]=vis[i]=0,a[i]=-1;
	int p=-1; ct=0;
    for(int i=0;i<n;i++)
    {
    	pre[i]=0;
    	if(i<n-1) pre[i]=query(i+1,n-1);
    	if(!pre[i]) {p=i; break;}
	}
	for(int i=n-1;i>p;i--) suf[i]=query(0,i-1);
	a[0]=pre[0],a[n-1]=suf[n-1];
	for(int i=1;i<n;i++) if(pre[i]!=pre[i-1]) a[i]=pre[i];
	for(int i=n-2;i>=0;i--) if(suf[i]!=suf[i+1]) a[i]=suf[i];
	for(int i=0;i<n;i++)
	{
		if(a[i]==-1) lim[i]=max(pre[i],suf[i]),pos[++ct]=i;
		else vis[a[i]]=1;
	}
	sort(pos+1,pos+1+ct,cmp);
	for(int i=n-1;i>=0;i--) if(!vis[i]) a[pos[ct]]=i,ct--;
	vector <int> res; res.clear();
	for(int i=0;i<n;i++) res.push_back(a[i]);
	return res;
}
