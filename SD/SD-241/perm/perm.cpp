#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,cl[50005],cr[50005],p[50005];
void init(int c, int t) {
	C=c;
    return;
}
std::vector<int> perm(int n) {
	memset(cl,0,sizeof cl);
	memset(cr,0,sizeof cr);
	memset(p,-1,sizeof p);
	int pos=0;
	int l=0,r=n-1;
	if(C!=9&&C!=10){
		while(l<=r){
			int mid=l+r>>1;
			int get=query(0,mid);
			if(get>0){
				pos=mid;
				r=mid-1;
			}
			else l=mid+1;
		}
	}
	int nl=pos,nr=pos;
	int now=1;
	vector<int>s(n);
	if(C==11||C==12){
		while(nl>0||nr<n-1){
			while(nl>0){
				--nl;
				int get=query(nl,nr);
				if(get>now+1){
					s[nl]=now;
					s[nr]=now+1;
					now=get;
				}
				else if(get==now){
					break ;	
				}
				else{
					s[nl]=now;
					now=get;
				}
			}
			while(nr<n-1){
				++nr;
				int get=query(nl,nr);
				if(get>now+1){
					s[nr]=now;
					s[nl]=now+1;
					now=get;
				}
				else if(get==now){
					break ;	
				}
				else{
					s[nr]=now;
					now=get;
				}
			}
		}
		return s;
	}
	while(nl>0&&nr<n-1){
		int get;
		if(cl[nr]){
			get=cl[nr];	
		}
		else get=query(0,nr);
		if(get==now){
			if(cr[nl]){
				get=cr[nl];
			}
			else get=query(nl,n-1);
			while(nr<n-1){
				++nr;
				int tmp=query(nl,nr);
				if(tmp>now){
					s[nr]=now;
					p[now]=nr;
					now=tmp;
				}
				if(tmp==get) break ;
			}
		}
		else{
			while(nl>0){
				--nl;
				int tmp=query(nl,nr);
				if(tmp>now){
					s[nl]=now;
					p[now]=nl;	
					now=tmp;
				}
				if(tmp==get) break ;
			}
		}
	}
	while(nl>0){
		--nl;
		int tmp=query(nl,nr);
		if(tmp>now){
			s[nl]=now;
			p[now]=nl;
			now=tmp;	
		}
	}	
	while(nr<n-1){
		++nr;
		int tmp=query(nl,nr);
		if(tmp>now){
			s[nr]=now;
			p[now]=nr;
			now=tmp;
		}
	}
	queue<int>q;
	nl=pos,nr=pos;
	p[0]=pos;
	for(int i=1;i<=n-1;++i){
		if(p[i]==-1){
			s[q.front()]=i;
			q.pop();
		}
		else{
			for(int j=nr+1;j<p[i];++j){
				q.push(j);
			}
			for(int j=p[i]+1;j<nl;++j){
				q.push(j);	
			}
			nl=min(nl,p[i]);
			nr=max(nr,p[i]);
		}
	}
	return s;
}
