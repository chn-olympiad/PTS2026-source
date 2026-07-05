#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t){
	
}

int get(int l,int r){
	return query(l-1,r-1);
}

const int N=3e4+5;

int f[N],g[N],p,a[N],ll[N],rr[N],id[N];
bool vis[N];
priority_queue<pair<int,int>> q;

bool cmp(int a,int b){
	return ll[a]<ll[b];
}

std::vector<int> perm(int n){
	p=1;
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	memset(a,0,sizeof(a));
	memset(ll,0,sizeof(ll));
	memset(rr,0,sizeof(rr));
	memset(id,0,sizeof(id));
	memset(vis,0,sizeof(vis));
	f[n]=n;
	for(int i=n-1;i>=1;i--){
		f[i]=get(1,i);
		if(!f[i]){
			p=i+1;
			break;
		}
	}
	g[1]=n;
	for(int i=p;i>=2;i--) g[i]=get(i,n);
	vis[0]=1;
	for(int i=0;i<n;i++) ll[i]=1,rr[i]=n;
	for(int i=2;i<=min(p+1,n);i++){
		if(g[i]!=g[i-1]){
			vis[g[i]]=1,a[i-1]=g[i];
			for(int j=g[i-1]-1;j>=g[i]+1;j--) ll[j]=i;
		}
	}
	for(int i=n-1;i>=max(p-1,1);i--){
		if(f[i]!=f[i+1]){
			vis[f[i]]=1,a[i+1]=f[i];
			for(int j=f[i+1]-1;j>=f[i]+1;j--) rr[j]=i;
		}
	}
	for(int i=1;i<=n;i++) id[i]=i-1;
	sort(id+1,id+n+1,cmp);
	int j=0;
	for(int i=1;i<=n;i++){
		while(j<n&&ll[id[j+1]]<=i){
			j++;
			int o=id[j];
			if(vis[o]) continue;
			q.push({-rr[o],o});
		}
		if(i==p||a[i]) continue;
		a[i]=q.top().second;
		q.pop();
	}
	vector<int> ans;
	for(int i=1;i<=n;i++) ans.push_back(a[i]);//,cout<<a[i]<<" ";
//	cout<<"\n";
	return ans;
}



