#include "perm.h"
#include<bits/stdc++.h>
constexpr int _=3e4+5;
int a[_],b[_];
std::basic_string<int>c[_];
std::set<int>st;
std::vector<int>ans;
std::vector<int>perm(int n){
	memset(a,-1,sizeof a);
	memset(b,-1,sizeof b);
	for(int i=0;i<n;++i)c[i].clear();
    int x=n,pos=n;
    for(int i=1;i<n;++i){
        int v=query(i,n-1);
        if(v<x)a[i-1]=x=v;
        if(v==0){pos=i-1;break;}
    }
    x=n;
    for(int i=n-2;i>=pos;--i){
        int v=query(0,i);
        if(v<x)a[i+1]=x=v;
    }
	for(int i=0;i<n;++i)if(~a[i])b[a[i]]=i;
	x=1;
    int l=pos;
	for(int i=1;i<n;++i)if(~b[i]){
		for(int j=x+1;j<i;++j)c[l]+=j;
		int p=b[i];
		if(p<l)l=p;
		x=i;
	}
	for(int j=x+1;j<n;++j)c[l]+=j;
	st.clear();
	for(int i=0;i<n;++i){
		for(int x:c[i])st.insert(x);
		if(a[i]==-1){
			int x=*st.begin();
			st.erase(x);a[i]=x;
		}
	}
	// for(int i=0;i<n;++i)printf("%d%c",a[i]," \n"[i==n-1]);
	ans.clear();
	for(int i=0;i<n;++i)ans.push_back(a[i]);
	return ans;
}
void init(int C,int T){;}