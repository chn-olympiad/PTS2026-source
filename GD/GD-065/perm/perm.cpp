#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int T,C,op[N],pre[N],nex[N],w[N],bg[N],sm[N],b[N];
set<int>s;
void init(int c,int t){T=t,C=c;}
bool cmp(int x,int y){return sm[x]-bg[x]<sm[y]-bg[y];}
std::vector<int>perm(int n){
	s.clear();
	for(int i=0;i<n;i++){
		sm[i]=1e9,bg[i]=0;
		w[i]=0,b[i+1]=i;
		s.insert(i+1);
	}
	w[0]=1,pre[n]=nex[1]=n;
	for(int i=n-1;i;i--){
		pre[i]=query(0,i-1);
		if(pre[i]==0){
			w[0]=i+1;
			break;
		}
	}
	s.erase(w[0]);
	for(int i=2;i<=w[0];i++)nex[i]=query(i-1,n-1);
	int la=0;
	for(int i=w[0]+1;i<=n;i++){
		if(pre[i]!=pre[i-1]){
			w[pre[i-1]]=i;
			s.erase(i);
			for(int j=pre[i-1]+1;j<pre[i];j++)sm[j]=i-1;
			for(int j=la+1;j<pre[i-1];j++)sm[j]=min(sm[j],i-1);
			la=pre[i-1];
		}
	}
	la=0;
	for(int i=1;i<pre[w[0]];i++)sm[i]=w[0]-1;
	for(int i=w[0]-1;i;i--){
		if(nex[i]!=nex[i+1]){
			w[nex[i+1]]=i;
			s.erase(i);
			for(int j=nex[i+1]+1;j<nex[i];j++)bg[j]=i+1;
			for(int j=la+1;j<nex[i-1];j++)bg[j]=max(bg[j],i+1);
		}
	}
	for(int i=1;i<nex[w[0]];i++)bg[i]=w[0]+1;
	sort(b+1,b+1+n,cmp);
	for(int i=1;i<=n;i++){
		if(w[b[i]]!=0)continue;
		int x=*s.lower_bound(bg[i]);
		w[b[i]]=x;
		s.erase(x);
	}
	vector<int>as(n);
	for(int i=0;i<n;i++)as[w[i]-1]=i;
	return as;
}