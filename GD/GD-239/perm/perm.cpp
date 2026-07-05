#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=3e4+5;
int qy[N];
bool vis[N];
void init(int c,int t){return;}
std::vector<int> perm(int n){
	vector<int>ans(n,-1);
	priority_queue<int>q;
	for(int i=0;i<n;++i)
		ans[i]=qy[i]=-1,vis[i]=0;
	qy[0]=n;
	int p(n-1);
	for(int i=1;i<n;++i){
		qy[i]=query(i,n-1);
		if(qy[i]<qy[i-1]){
			ans[i-1]=qy[i];
			vis[qy[i]]=1;
			if(!qy[i]){
				p=i-1;
				break;
			}
		}
	}
	ans[p]=0,vis[0]=1;
	for(int i=0;i<p;++i)
		if(ans[i]==-1)q.push(i);
	int l(1);
	for(int i=p;i<n;++i){
		if(i!=n-1)qy[i]=query(0,i);
		else qy[i]=n;
		if(i!=p)q.push(i);
		if(qy[i]>l){
			for(int j=l;j<qy[i];++j){
				if(vis[j])continue;
				int nw=q.top();
				q.pop();
				ans[nw]=j;
				vis[j]=1;
			}
			l=qy[i];
		}
	}
	for(int j=l;j<n;++j){
		if(vis[j])continue;
		int nw=q.top();
		q.pop();
		ans[nw]=j;
		vis[j]=1;
	}
	return ans;
}
