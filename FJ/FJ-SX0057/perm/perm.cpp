#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace Falcons{
	const int N=3e4+10;
	bool vis[N];
	vector<int> q;
	vector<int> solve(int n){
		int head=0;
		int nl=-1,nr=-1,l=0,r=n-1,pos=0,nw=1,x,y;
		q.clear();
		for (int i=0;i<n;i++) vis[i]=0,q.push_back(-1);
		while(l<=r){
			int mid=(l+r)/2;
			if(query(0,mid)!=0){
				pos=mid;
				r=mid-1;
			} else l=mid+1;
		}
		nl=nr=pos;
		q[pos]=0;
		vis[0]=1;
		while(nl!=0||nr!=n-1){
//			cout<<nw<<"|";
			if(nl==0||query(0,nr)==nw){
				l=nr+1,r=n-1,pos=nr+1,x=0,y=0;
				while(l<=r){
					int mid=(l+r)/2;
					x=query(nl,mid);
					if(x!=nw){
						y=x;
						pos=mid;
						r=mid-1;
					} else l=mid+1;
				}
				q[pos]=nw;
				vis[nw]=1;
				for (int j=nl;j<=nr;j++){
					if(q[j]==-1){
						while(vis[head]) head++;
						if(head>nw) break;
						q[j]=head;
						vis[head]=1;
					}
				}
				nr=pos;
				nw=y;
			} else {
				l=0,r=nl-1,pos=nl-1,x=0,y=0;
				while(l<=r){
					int mid=(l+r)/2;
					x=query(mid,nr);
					if(x!=nw){
						y=x;
						pos=mid;
						l=mid+1;
					} else r=mid-1;
				}
				q[pos]=nw;
				vis[nw]=1;
				for (int j=nl;j<=nr;j++){
					if(q[j]==-1){
						while(vis[head]) head++;
						if(head>nw) break;
						q[j]=head;
						vis[head]=1;
					}
				}
				nl=pos;
				nw=y;
			}
		}
		queue<int> lt;
		for (int i=0;i<n;i++){
			if(!vis[i]) lt.push(i);
		}
		for (int i=0;i<n;i++){
			if(q[i]==-1){
				q[i]=lt.front();
				lt.pop();
			}
		}
//		puts("");
		return q;
	}
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	return Falcons::solve(n);
}
//给的交互库实现 O(n^3)???
//Falcons 拿下科隆 Major
