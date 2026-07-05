#include "perm.h"
#include<bits/stdc++.h>
#define N 30005
using namespace std;
int b[N],id[N],cnt,p[N],las[N],s[N],g[N];
bitset<N>t1[N],t2[N];
bitset<N>em,em2;
void init(int c, int t){}
bool cmp(int x,int y){return b[x]<b[y];}
vector<int> perm(int n){
	bool ls=0;cnt=0;
	int t[N]={};bitset<N>ok=em;
	int la=-1,lo=0,las=0,pp=0;
	memset(s,0,sizeof(s));
	memset(g,0,sizeof(g));
	for(int i=0;i<n;i++)t1[i]=t2[i]=em,em2[i]=1;
	for(int i=0;i<n;i++){
		b[i]=-1;t[i]=-1;
		int o=(ls?query(0,i-1):query(i+1,n-1));
		p[i]=o;//las[i]=ls;
		if(o==0)ls=1,ok[t[pp=i]=0]=1;
	}for(int i=pp-1,lp=0;i>=0;i--){
		g[i]=p[i];
		t1[i+1][p[i]]=1;
	}for(int i=pp+1,lp=0;i<n;i++){
		s[i]=p[i];
		if(i)t2[i-1][p[i]]=1;
	}for(int i=1;i<n;i++)s[i]=max(s[i],s[i-1]),t1[i]=t1[i]|t1[i-1];
	for(int i=n-2;i>=0;i--)g[i]=max(g[i],g[i+1]),t2[i]=t2[i+1]|t2[i];
	for(int i=pp+1;i<n;i++)if(t[i]==-1){
		t1[i]=t1[i]|t2[i];t1[i]=~t1[i];
		s[i]=max(s[i],g[i]);
		int o=((t1[i]&(em2<<s[i])&~ok))._Find_first();
		ok[t[i]=o]=1;
	}for(int i=pp-1;i>=0;i--)if(t[i]==-1){
		t1[i]=t1[i]|t2[i];t1[i]=~t1[i];
		s[i]=max(s[i],g[i]);
		int o=((t1[i]&(em2<<s[i])&~ok))._Find_first();
		ok[t[i]=o]=1;
	}vector<int>p;
	for(int i=0;i<n;i++)p.push_back(t[i]);
	return p;
}