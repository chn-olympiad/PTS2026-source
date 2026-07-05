#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int ans[100005];
int pos0;
int val[100005],cnt=0; 
int ID;
void init(int c, int t){
	ID=c;
    return ;
}
int vall[100005];
std::vector<int> perm(int n){
	for(int i=0;i<n;i++) ans[i]=-1;
	pos0=n-1;
	for(int i=0;i<n;i++){
		vall[i]=query(i,n-1);
		if(vall[i]==0){
			pos0=i-1;
			break;
		}
	}
	ans[pos0]=0;
	int now=1;
	int nowl=pos0;
	int nowr=pos0;
	queue<int>q;
	while(now<n){
		if(vall[nowl]>now){
			while(1){
				nowr++;
				q.push(nowr);
				int x=query(nowl,nowr);
				if(x>now){
					ans[nowr]=now;
					int _=now+1;
					while(_<x){
						int y=q.front();
						q.pop();
						if(ans[y]!=-1) continue;
						ans[y]=_;
						_++;
					}
					now=x;
					break;
				}
			}
		}else{
			while(1){
				nowl--;
				q.push(nowl);
				int x;
				if(nowr==n-1) x=vall[nowl];
				else x=query(nowl,nowr);
				if(x>now){
					ans[nowl]=now;
					int _=now+1;
					while(_<x){
						int y=q.front();
						q.pop();
						if(ans[y]!=-1) continue;
						ans[y]=_;
						_++;
					}
					now=x;
					break;
				}
			}
		}
	}
	vector<int>_;
	for(int i=0;i<n;i++) _.push_back(ans[i]);
	return _;
}
