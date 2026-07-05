#include<bits/stdc++.h>
#include "perm.h"
#define N 30009
using namespace std;
int ans[N],n,vis[N];
int g1[N],g2[N];
int g[N],cnt,id[N];
vector<int>q;
void init(int c, int t){return;}
void A(){
	ans[0]=0;
	vis[0]=1;
	int now=n-1,r=n-1,mex=n;
	while(r>1){
		r--;
		int s=query(0,r);
		if(s<mex){
			ans[r+1]=s;
			mex=s;
			vis[s]=1;
			continue;
		}
		while(vis[now]==1)now--;
		ans[r+1]=now;
		vis[now]=1,now--;
	}
	while(vis[now]==1)now--;
	if(r==1)ans[r]=now;
}
void B(){
	int l=0,r=n-1,now=n-1;
	while(l<r){
		r--;
		int s=query(l,r);
		if(s==now){
			ans[r+1]=now;
			now--;
			continue;
		}
		ans[r+1]=s;
		for(int i=now;i>=s+1;i--)ans[l]=i,l++;
		now=s-1;
	}
	if(l==r)ans[r]=now;
}
int fa[N],fa2[N];
int find(int x){
	if(fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
int find2(int x){
	if(fa2[x]==x)return x;
	return fa2[x]=find2(fa2[x]);
}
int now;
void work(int mexx,int L,int type){
	if(type==0){
		int dian=L;
		while(now<=mexx-1){
			if(vis[now]){
				now++;
				continue;
			}
			int nxt=find(dian);
			ans[nxt]=now;
			fa[nxt]=find(nxt+1);
			if(nxt!=0)fa2[nxt]=find2(nxt-1);
			dian=nxt;
			vis[now]=1;
			now++;
		}
		return;
	}
	int dian=L;
	while(now<=mexx-1){
		if(vis[now]){
			now++;
			continue;
		}
		int nxt=find2(dian);
		ans[nxt]=now;
		fa[nxt]=find(nxt+1);
		if(nxt!=0)fa2[nxt]=find2(nxt-1);
		dian=nxt;
		vis[now]=1;
		now++;
	}
}
void solve(){
	g1[n-1]=n;
	int w=0;
	for(int i=n-2;i>=0;i--){
		g1[i]=query(0,i);
		if(g1[i]!=g1[i+1])ans[i+1]=g1[i];
		if(g1[i]==0){
			w=i+1;
			break;
		}
	}//r->l
	if(w==0)ans[0]=0;
	g2[0]=n;
	for(int i=1;i<=w;i++){
		g2[i]=query(i,n-1);
		if(g2[i]!=g2[i-1])ans[i-1]=g2[i];
	}//l->r
	int zero=0;
	for(int i=0;i<=n-1;i++){
		if(ans[i]!=-1){
			vis[ans[i]]=1;
			fa[find(i)]=find(i+1);
			if(i!=0)fa2[find2(i)]=find2(i-1);
			g[++cnt]=ans[i],id[cnt]=i;
			if(ans[i]==0)zero=cnt;
		}
	}
	int l=zero,r=zero,L=w,R=w;
	now=1;
	while(l>1&&r<cnt){
		int mexx=0;
		if(g[l-1]<g[r+1]){
			l--;
			L=id[l];
			mexx=g[r+1];
			if(l-1>=1)mexx=min(mexx,g[l-1]);
			work(mexx,L,0);
		}
		else{
			r++;
			R=id[r];
			int mexx=g[l-1];
			if(r+1<=n-1)mexx=min(mexx,g[r+1]);
			work(mexx,R,1);
		}
	}
	while(l>1){
		l--;
		L=id[l];
		int mexx=g[l-1];
		if(l==1)mexx=n;
		work(mexx,L,0);
	}
	while(r<cnt){
		r++;
		R=id[r];
		int mexx=g[r+1];
		if(r==cnt)mexx=n;
		work(mexx,R,1);
	}
}
vector<int> perm(int m){
	n=m,cnt=0;
	if(1<=f&&f<=3)s1();
	else if(4<=f&&f<=8)s2();
	else if(9<=f&&f<=10)A();
	else if(11<=f&&f<=12)B();
	else if(13<=f&&f<=14)C();
	else s3();
	/*for(int i=0;i<=n;i++)fa2[i]=fa[i]=i,ans[i]=-1;
	solve();*/ 
	for(int i=0;i<=n-1;i++){
		q.push_back(ans[i]);
		ans[i]=-1;
		id[i]=g[i]=g1[i]=g2[i]=vis[i]=0;
	}
	return q;
}
	
