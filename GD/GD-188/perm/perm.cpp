#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> p;
int pos[30010];
deque<int> ps;
set<int> s;
int f[30010],g[30010];
vector<int> perm(int n) {
	p.clear(),p.shrink_to_fit();
	for(int i=0;i<=n;i++) pos[i]=-1,f[i]=-1,g[i]=-1;
	for(int i=0;i<n;i++) p.push_back(0);
    int res=0,l=1,r=n,now;
    while(l<=r){
    	int mid=(l+r)>>1;
    	f[mid-1]=query(0,mid-1);
    	g[f[mid-1]]=max(g[f[mid-1]],mid-1);
    	if(f[mid-1]!=0){
    		res=mid-1;
    		r=mid-1;
		}
		else l=mid+1;
	}
	pos[0]=res;
	l=res,r=res,now=1;
//	int res=n-2,l,r,now=0;
//	f[n-1]=n;
//	s.clear();
//	for(int i=0;i<n;i++) s.insert(i);
//    while(1){
//    	f[res]=query(0,res);
//    	if(f[res]!=f[res+1]) p[res+1]=f[res],pos[f[res]]=res+1,s.erase(f[res]);
//    	else{
//    		int tmp=(*s.upper_bound(f[res]));
//    		s.erase(tmp);
//    		p[res+1]=tmp;
//    		pos[tmp]=res+1;
//		}
//    	if(f[res]==0) break;
//    	res--;
//	}
//	l=res+1,r=res+1,now=1;
	while(now<n){
//		while(now<n&&pos[now]!=-1) res=pos[now],now++;
//		if(now>=n) break;
		if(l&&f[r]==-1) f[r]=query(0,r);
//		if(l&&(f[r]==-1&&pos[now]==-1)) f[r]=query(0,r);
		if(l&&(f[r]>now)){  //1~r
			int lmex=now;
//			cout<<now<<'\n';
			while(l){
				l--;
				int tmp=query(l,r);
				if(tmp>now){now=tmp;break;}
				else now=tmp,ps.push_front(l);
			}
//			while(now<n&&pos[now]!=-1) r=pos[now],now++;
//			if(!l&&now==lmex){
//				while(!ps.empty()){
//					int tmp=(*s.lower_bound(lmex));
//					s.erase(tmp);
//					p[ps.front()]=tmp;
//					pos[tmp]=ps.front();
//					ps.pop_front();
//				}
//				break;
//			}
			p[l]=lmex;
			pos[lmex]=l;
//			ps.pop_front();
//			cout<<now<<' '<<lmex<<' '<<l<<'\n';
			for(int i=lmex+1;i<now;i++){
				pos[i]=ps.back();
				p[ps.back()]=i;
				ps.pop_back();
			}
//			s.erase(lmex);
//			cout<<l<<' '<<r<<' '<<lmex<<'\n';
//			while(!ps.empty()){
//				int tmp=(*s.upper_bound(lmex));
//				if(tmp>=now) break;
//				s.erase(tmp);
//				p[ps.front()]=tmp;
//				pos[tmp]=ps.front();
//				ps.pop_front();
//			}
		}  
		else{  //l~n-1
//			if(pos[now]!=-1){
//				r=pos[now];
//				continue;
//			}
			for(;r+1<=g[now];r++) ps.push_back(r+1);
			int lmex=now;
			while(r<n-1){
				r++;
				int tmp=query(l,r);
				if(tmp>now){now=tmp;break;}
				else now=tmp,ps.push_back(r);
			}
			p[r]=lmex;
			pos[lmex]=r;
			for(int i=lmex+1;i<now;i++){
				pos[i]=ps.back();
				p[ps.back()]=i;
				ps.pop_back();
			}
		}
	}
    return p;
}
/*
0 1
6
4 2 3 5 0 1

*/ 
