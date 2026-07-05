#include"starmap.h"
#include<bits/stdc++.h>
#define N 507

using namespace std;

int C,n,m,k,p,G[N][N];

void init(int c,int t) {C=c;}

//int tot,a[50007][207],b[207][207],c[207],flg[50007];
//bitset<50007> id[207];

//void add(int u){
//	bitset<50007> tmp(0);tmp[u]=1;
//	for(int i=n*(n-1)/2;i;i--) if(a[u][i]){
//		if(b[i][0]){
//			for(int j=i;j;j--) a[u][j]^=b[i][j];
//			tmp^=id[i];
//		}
//		else{
//			b[i][0]=1,id[i]=tmp;
//			for(int j=i;j;j--) b[i][j]=a[u][j];
//			break;
//		}
//	}
//}
//
//mt19937_64 rnd(time(0));
//unsigned long long hs[207],val[207];

//void solve(){
//	tot=0;
//	for(int i=1;i<=n*(n-1)/2;i++) b[i][0]=0,id[i].reset();
//	int x=0,ans=0;
//	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) c[++x]=G[i][j],ans+=G[i][j];
//	for(int w=0;w<1<<n;w++) if(__builtin_popcount(w)==k){
//		tot++,x=flg[tot]=0;
//		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) a[tot][++x]=((w>>i-1&1)&&(w>>j-1&1));
//		add(tot);
//	}
//	for(int i=1;i<=n*(n-1)/2;i++) hs[i]=rnd();
//	for(int i=1;i<=n*(n-1)/2;i++) if(b[i][0]){
//		for(int j=i;j;j--) if(b[i][j]) val[j]^=hs[i];
//	}
//	map<unsigned long long,vector<int>> mp;
//	for(int i=1;i<=n*(n-1)/2;i++) mp[val[i]].push_back(i);
//	for(auto p:mp){
//		vector<int> tmp=p.second;
//		int c1=tmp.size(),c2=0;
//		for(int i:tmp) if(c[i]) c2++;
//		if(c2<c1-c2) ans+=c1-c2*2;
//	}
//	report(ans);
//	for(int i=1;i<=n*(n-1)/2;i++) if(b[i][0]){
//		for(int j=i;j;j--) if(b[i][j]) printf("%d ",j);puts("");
//		for(int j=i-1;j;j--) if(b[j][0]&&b[i][j]){
//			int x=b[j][0];
//			for(int k=i;k;k--) b[i][k]^=b[x][k];
//			id[i]^=id[x];
//		}
//		int c1=0,c2=0;
//		for(int j=i;j;j--) if(b[i][j]){
//			c1++;
//			if(c[j]) c2++;
//			b[j][0]=i;
//		}
//		if(c2<c1-c2){
//			ans+=c1-c2*2;
//			for(int j=1;j<=tot;j++) if(id[i][j]) flg[j]^=1;
//		}
//	}
//	report(ans),tot=0;
//	for(int w=0;w<1<<n;w++) if(__builtin_popcount(w)==k){
//		tot++;
//		if(flg[tot]){
//			vector<int> tmp;
//			for(int i=1;i<=n;i++) if(w>>i-1&1) tmp.push_back(i);
//			invert(tmp);
//		}
//	}
//}

//void solve(){
//	for(int )
//}

int A[N];

void starmap(int n_,int m_,int k_,int p_,vector<int> u_,vector<int> v_){
	n=n_,m=m_,k=k_,p=p_,memset(G,0,sizeof(G));
	for(int i=0;i<m_;i++) G[u_[i]][v_[i]]=G[v_[i]][u_[i]]=1;
	if(k==2){
		report(n*(n-1)/2);vector<int> arr(2);
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!G[i][j]) arr[0]=i,arr[1]=j,invert(arr);
		return;
	}
//	if(n<=8&&p==500) return solve();
	int ans=n*(n-1);
	for(int i=n;i;i--){
		int cnt=-1;
		for(int j=1;j<=n;j++) cnt+=!G[i][j];
		if(cnt&1) ans--;
	}
	report(ans/2);
	for(int i=1;i<=n;i++){
		A[i]=0;
		for(int j=1;j<=n;j++) if(i!=j&&!G[i][j]) A[i]++;
	}
	while(1){
		int x=0;
		for(int i=1;i<=n;i++) if(A[i]>1) x=i;
		if(!x) break;
		int p=0,q=0;
		for(int i=1;i<=n;i++) if(i!=x&&!G[x][i]) q=p,p=i;
		vector<int> tmp;tmp.push_back(x),tmp.push_back(p),tmp.push_back(q);
		invert(tmp);
		A[x]-=2,G[x][p]=G[x][q]=G[p][x]=G[q][x]=1,G[p][q]^=1,G[q][p]^=1;
		if(G[p][q]) A[p]-=2,A[q]-=2;
	}
}
