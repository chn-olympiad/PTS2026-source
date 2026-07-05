#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int testcase;
void init(int c, int t) {
	testcase=c;
    return;
}
int p[30010],vis[30010],p0;
std::vector<int> perm(int n) {
    for(int i=0;i<n;++i){
    	p[i]=-1; 
    	vis[i]=-1;
	}
	p0=-1;
	int ret=-1;
	int nl=0,nr=n-2;
	int minn=n+1;
	while(ret!=0 && nr>-1){
		ret=query(nl,nr);
		if(ret<minn){
			p[nr+1]=ret;
			vis[ret]=nr+1;
			minn=ret;
		}
		--nr;
	}
	if(nr==-1){
		p0=0;
		p[0]=0;
		vis[0]=1;
	}
	for(int i=0;i<n;++i){
		if(p[i]==0){
			p0=i;
			vis[0]=p0;
			break;
		}
	}
	nl=1,nr=n-1;
	minn=n+1;
	ret=-1;
	while(ret!=0 && nl<=p0){
		ret=query(nl,nr);
		if(ret<minn){
			p[nl-1]=ret;
			vis[ret]=nl-1;
			minn=ret;
		}
		++nl;
	}
	queue<int> q;
	nl=p0,nr=p0;
	for(int i=1;i<n;++i){
		if(vis[i]!=-1){
			while(vis[i]<nl){
				--nl;
				if(p[nl]==-1){
					q.push(nl);
				}
			}
			while(vis[i]>nr){
				++nr;
				if(p[nr]==-1){
					q.push(nr);
				}
			}
		}else{
			p[q.front()]=i;
			vis[i]=q.front();
			q.pop();
		}
	}
	vector<int> ans;
	for(int i=0;i<n;++i){
		ans.push_back(p[i]);
	}
	return ans;
}
//final ver.

/*
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int testcase=0;
void init(int c, int t) {
	testcase=c;
    return;
}
int p[30010],p0=-1;
int vis[30010];
std::vector<int> perm(int n) {
	for(int i=0;i<n;++i){
		p[i]=-1;
		vis[i]=0;
	}
	p0=-1;
	priority_queue<int> pq2;
	priority_queue<int,vector<int>,greater<int> > pq1;
	if(testcase==9 || testcase==10){
		p0=0;
		p[0]=0;
		vis[0]=1;
		int now=1,nmax=0;
		while(now<n){
			int ret=query(0,now);
			if(ret>nmax+1){
				p[now]=nmax+1;
				nmax=ret-1;
				for(int i=ret-1;i>=p[now]+1;--i){
					while(p[pq1.top()]!=-1) pq1.pop();
					p[pq1.top()]=i;
					pq1.pop();
				} 
			}else{
				pq1.push(now); 
			}
			++now;
		}
		for(int i=0;i<n;++i){
			if(p[i]!=-1){
				vis[p[i]]=1;
			}
		}
		queue<int> q;
		for(int i=0;i<n;++i){
			if(!vis[i]) q.push(i);
		}
		for(int i=0;i<n;++i){
			if(p[i]==-1){
				p[i]=q.front();
				q.pop();
			}
		}
		vector<int> ans;
		for(int i=0;i<n;++i){
			ans.push_back(p[i]);
		}
		return ans;
	}
	if(testcase==11 || testcase==12){
		int l=0,r=n-1;
		while(l<r){
			int mid=l+(r-l)/2;
			int ret=query(l,mid);
			if(ret==0){
				l=mid+1;
			}else{
				r=mid;
			}
		}
		p0=l;
		p[p0]=0;
		int nl=p0,nr=p0,nmax=0;
		while(nl!=0 && nr!=n-1){
			if(nl-1<=n-nr-1){
				--nl;
				int ret=query(nl,nr);
				if(ret==nmax+1){
					++nl;
					++nr;
					p[nr]=nmax+1;
					nmax=p[nr];
				}else{
					p[nl]=nmax+1;
					nmax=p[nl];
				}
			}else{
				++nr;
				int ret=query(nl,nr);
				if(ret==nmax+1){
					--nr;
					--nl;
					p[nl]=nmax+1;
					nmax=p[nl];
				}else{
					p[nr]=nmax+1;
					nmax=p[nr];
				}
			}
		}
		if(nl!=0){
			for(int i=nl-1,j=nmax+1;i>=0;--i,++j){
				p[i]=j;
			}
		}
		if(nr!=n-1){
			for(int i=nr+1,j=nmax+1;i<=n-1;++i,++j){
				p[i]=j;
			}
		}
		vector<int> ans;
		for(int i=0;i<n;++i){
			ans.push_back(p[i]);
		}
		return ans;
	}
	int l=0,r=n-1;
	while(l<r){
		int mid=l+(r-l)/2;
		int ret=query(l,mid);
		if(ret==0){
			l=mid+1;
		}else{
			r=mid;
		}
	}
	p0=l;
	p[p0]=0;
	int fx,nl=p0,nr=p0,nmax=0;
	while(nr!=n-1 && nl!=0){
		int ttmp,tan=0;
		int now_aim;
		if(nl>=n-nr-1){
			ttmp=query(0,nr);
			if(ttmp==nmax+1){
				fx=1;	//right
				now_aim=ttmp+1;
			}else{
				fx=0;	//left
				now_aim=ttmp;
				tan=1;
			}
		}else{
			ttmp=query(nl,n-1);
			if(ttmp==nmax+1){
				fx=0;	//left
				now_aim=ttmp+1;
			}else{
				fx=1;	//right
				now_aim=ttmp;
				tan=1;
			}
		}
		
		
		if(fx==0){
			int ret=-1;
			while(ret<now_aim){
				--nl;
				ret=query(nl,nr);
				if(ret>nmax+1){
					p[nl]=nmax+1;
					nmax=ret-1;
					for(int i=ret-1;i>=p[nl]+1;--i){
						while(p[pq1.top()]!=-1){
							pq1.pop();
						}
						p[pq1.top()]=i;
						pq1.pop();
					}
				}else{
					pq1.push(nl);
					pq2.push(nl);
				}
			}
		}else{
			int ret=-1;
			while(ret<now_aim){
				++nr;
				ret=query(nl,nr);
				if(ret>nmax+1){
					p[nr]=nmax+1;
					nmax=ret-1;
					for(int i=ret-1;i>=p[nr]+1;--i){
						while(p[pq2.top()]!=-1){
							pq2.pop();
						}
						p[pq2.top()]=i;
						pq2.pop();
					}
				}else{
					pq1.push(nr);
					pq2.push(nr);
				}
			}
		}
		if(!tan) continue;
		fx^=1;
		++now_aim;
		if(fx==0){
			int ret=-1;
			while(ret<now_aim){
				--nl;
				ret=query(nl,nr);
				if(ret>nmax+1){
					p[nl]=nmax+1;
					nmax=ret-1;
					for(int i=ret-1;i>=p[nl]+1;--i){
						while(p[pq1.top()]!=-1){
							pq1.pop();
						}
						p[pq1.top()]=i;
						pq1.pop();
					}
				}else{
					pq1.push(nl);
					pq2.push(nl);
				}
			}
		}else{
			int ret=-1;
			while(ret<now_aim){
				++nr;
				ret=query(nl,nr);
				if(ret>nmax+1){
					p[nr]=nmax+1;
					nmax=ret-1;
					for(int i=ret-1;i>=p[nr]+1;--i){
						while(p[pq2.top()]!=-1){
							pq2.pop();
						}
						p[pq2.top()]=i;
						pq2.pop();
					}
				}else{
					pq1.push(nr);
					pq2.push(nr);
				}
			}
		}
	}
	if(nl!=0){
		int ret=-1;
		while(ret<n){
			--nl;
			ret=query(nl,nr);
			if(ret>nmax+1){
				p[nl]=nmax+1;
				nmax=ret-1;
				for(int i=ret-1;i>=p[nl]+1;--i){
					while(p[pq1.top()]!=-1){
						pq1.pop();
					}
					p[pq1.top()]=i;
					pq1.pop();
				}
			}else{
				pq1.push(nl);
				pq2.push(nl);
			}
		}
	}
	if(nr!=n-1){
		int ret=-1;
		while(ret<n){
			++nr;
			ret=query(nl,nr);
			if(ret>nmax+1){
				p[nr]=nmax+1;
				nmax=ret-1;
				for(int i=ret-1;i>=p[nr]+1;--i){
					while(p[pq2.top()]!=-1){
						pq2.pop();
					}
					p[pq2.top()]=i;
					pq2.pop();
				}
			}else{
				pq1.push(nr);
				pq2.push(nr);
			}
		}
	}
	for(int i=0;i<n;++i){
		if(p[i]!=-1){
			vis[p[i]]=1;
		}
	}
	queue<int> q;
	for(int i=0;i<n;++i){
		if(!vis[i]) q.push(i);
	}
	for(int i=0;i<n;++i){
		if(p[i]==-1){
			p[i]=q.front();
			q.pop();
		}
	}
	vector<int> ans;
	for(int i=0;i<n;++i){
		ans.push_back(p[i]);
	}
	return ans;
}
*/
