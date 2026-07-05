#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int pre[30005],suf[30005];
int ans[30005];
int cc;
void init(int c, int t) {
	cc=c;
    return;
}
set<int>s;
void _10pts(int n){
	for(int i=1;i<=n;i++)pre[i]=query(0,i-1);
	for(int i=1;i<=n;i++)s.insert(i-1);
	for(int i=n-1;i>=1;i--)if(pre[i]!=pre[i+1])ans[i+1]=pre[i],s.erase(pre[i]);
	for(int i=1;i<=n;i++)if(!ans[i])ans[i]=(*s.begin()),s.erase(ans[i]);
}
struct node{
	int l,r,shu;
}nd[30005];
int len;
bool okk[30005];
void wrk(int n){
	int l=-1,r=-1,nw=0;
	for(int i=1;i<=n;i++)ans[i]=-1,okk[i-1]=1;
	for(int i=1;i<=n;i++)if(query(i-1,i-1)){
		l=i;r=i;
		nw=1;
		ans[i]=0;
	}
	while(l>1||r<n){
		//cout<<l<<' '<<r<<endl;
		int ll=l-1,rr=r+1;
		while(1){
			if(ll>=1){
				int x=query(ll-1,r-1);
				if(x>nw){
					ans[ll]=nw;
					len++;
					nd[len].l=ll;
					nd[len].r=r;
					nd[len].shu=x;
					nw=x;
					l=ll;
					break;
				}
				ll--;
			}
			if(rr<=n){
				int x=query(l-1,rr-1);
				if(x>nw){
					ans[rr]=nw;
					len++;
					nd[len].l=l;
					nd[len].r=rr;
					nd[len].shu=x;
					nw=x;
					r=rr;
					break;
				}
				rr++;
			}
		}
	}
	len++;
	nd[len].l=1;nd[len].r=n;nd[len].shu=n;
	for(int i=1;i<=n;i++)if(ans[i]==-1)s.insert(i);
	for(int i=1;i<=n;i++)if(ans[i]!=-1)okk[ans[i]]=0;
	int p=1;
	//cout<<"okk"<<endl;
	for(int i=0;i<n;i++){
		if(!okk[i])continue;
		while(nd[p].shu<=i)p++;
		int pos=-1;
		while(1){
			set<int>::iterator it=s.lower_bound(nd[p].l);
		//	cout<<p<<' '<<(*it)<<' '<<nd[p].l<<' '<<nd[p].r<<endl;
		//	if(p>len)exit(0);
			if(it==s.end()||(*it)>nd[p].r)p++;
			else{
				pos=(*it);
				break;
			}
		}
		if(pos==-1)exit(-1);
		ans[pos]=i;
		s.erase(pos);okk[i]=0;
	}
//	cout<<"okkk"<<endl;
}
std::vector<int> perm(int n) {
	if(9<=cc&&cc<=10)_10pts(n);
	else wrk(n);
	vector<int>ret;ret.clear();
	for(int i=1;i<=n;i++)ret.push_back(ans[i]);
	s.clear();
	for(int i=1;i<=n;i++)ans[i]=0,len=0,okk[i]=0;
	return ret;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
