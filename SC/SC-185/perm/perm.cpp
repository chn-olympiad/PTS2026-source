#include "perm.h"
using namespace std;
int qpre[30005],qsuf[30005];
bool vis[30005];
void init(int c,int t){
	
}
vector<int> perm(int n){
	for(int i=0;i<n;i++)vis[i]=false;
	vector<int> now(n);
	for(int i=0;i<n;i++)now[i]=-1;
	qpre[0]=query(0,0);
	for(int i=1;i<n;i++){
		qpre[i]=query(0,i);
		if(qpre[i]!=qpre[i-1]){
			now[i]=qpre[i-1];
			vis[now[i]]=true;
		}
	}
	qsuf[n-1]=query(n-1,n-1);
	for(int i=n-2;i>=0;i--){
		qsuf[i]=query(i,n-1);
		if(qsuf[i]!=qsuf[i+1]){
			now[i]=qsuf[i+1];
			vis[now[i]]=true;
		}
	}
	for(int i=1;i<n-1;i++){
		if(now[i]==-1){
			int tmpl=qpre[i-1];
			int tmpr=qsuf[i+1];
			int mn=max(tmpl,tmpr)+1;
			for(int j=mn;j<n;j++){
				if(vis[j]==false){
					vis[j]=true;
					now[i]=j;
					break;
				}
			}
		}
	}
	return now;
}
