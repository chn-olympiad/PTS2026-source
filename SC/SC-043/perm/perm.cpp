#include<bits/stdc++.h>
#include "perm.h"
#define pb push_back
#define vi vector<int>
using namespace std;

const int maxn=3e4+10;

int type,a[maxn],nxt[maxn];
bool vis[maxn];
vi vec;
void init(int c, int t) {
	type=c;
    return;
}

vi perm(int n) {
	vec.clear();
	memset(vis,false,sizeof vis);
	memset(a,-1,sizeof a);
	for(int i=0;i<=n-1;i++) nxt[i]=i+1;
	int lst=0,cnt=0;
	
	a[0]=query(1,n-1); lst=a[0],vis[a[0]]=true;
	for(int i=1;i<=n-2;i++) {
	   	int now=query(i+1,n-1);
	   	if(now!=lst) a[i]=now,vis[a[i]]=true,lst=now;
	   	if(lst==0) break;
	}
	
	a[n-1]=query(0,n-2); lst=a[n-1],vis[a[n-1]]=true;
	for(int i=n-2;i>=1;i--) {
		if(a[i]==0) break;
	   	int now=query(0,i-1);
	   	if(now!=lst) a[i]=now,vis[a[i]]=true,lst=now;
	}
	
	for(int i=0;i<=n-1;i++) {
		if(a[i]==-1) {
			cnt=a[i-1];
			while(vis[cnt]) cnt=nxt[cnt];
			nxt[a[i-1]]=cnt+1,a[i]=cnt,vis[a[i]]=true;
		}
	}
	for(int i=0;i<=n-1;i++) vec.pb(a[i]);
	return vec;
}