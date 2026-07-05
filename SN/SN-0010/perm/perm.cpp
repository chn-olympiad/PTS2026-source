// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#include"perm.h"
#define il inline
using namespace std;

constexpr int MAXN=30005;
int c;

namespace sa{
	constexpr int MAXN=11;
	int qry[MAXN][MAXN];
	bool vis[MAXN];
	il vector<int>perm(int n){
		for(int l=0;l<n;l++)
			for(int r=l;r<n;r++)
				qry[l][r]=query(l,r);
		vector<int>ans(n);
		iota(ans.begin(),ans.end(),0);
		do{
			for(int l=0;l<n;l++){
				memset(vis,0,n);
				for(int r=l,mex=0;r<n;r++){
					vis[ans[r]]=1;
					while(vis[mex]) mex++;
					if(mex!=qry[l][r]) goto byby;
				}
			}
			return ans;
			byby:;
		}while(next_permutation(ans.begin(),ans.end()));
		return {-1};
	}
}
namespace sb{
	bool vis[MAXN];
	il vector<int>perm(int n){
		vector<int>ans(n);
		memset(vis,0,n+1);
		vis[0]=1;
		int lst=1;
		for(int i=1;i<n;i++){
			int qry=query(0,i);
			if(qry!=lst) ans[i]=lst,vis[lst]=1,lst=qry;
		}
		for(int i=1,now=1;i<n;i++){
			if(ans[i]) continue;
			while(vis[now]) now++;
			ans[i]=now,vis[now]=1;
		}
		return ans;
	}
}
namespace sc{
	int stk[MAXN],top;
	il vector<int>perm(int n){
		vector<int>ans(n);
		int L=0,R=0;
		for(int i=0,j=n-1;i<=j;i++,j--)
			if(query(i,i)){
				L=R=i;
				break;
			}else if(query(j,j)){
				L=R=j;
				break;
			}
		int lst=1;
		top=0;
		while(L>0||R<n-1){
			int PL=L,fk=top;
			while(L>0){
				int ask=query(L-1,R);
				if(ask!=lst){
					ans[L-1]=lst;
					int now=lst+1;
					while(now<ask) ans[stk[top--]]=now++;
					lst=ask;
					L--;
					goto byby;
				}else stk[++top]=L-1;
				L--;
			}
			L=PL;
			top=fk;
			while(R<n-1){
				int ask=query(L,R+1);
				if(ask!=lst){
					ans[R+1]=lst;
					int now=lst+1;
					while(now<ask) ans[stk[top--]]=now++;
					lst=ask;
					R++;
					goto byby;
				}else stk[++top]=R+1;
				R++;
			}
			byby:;
		}
		return ans;
	}
}
void init(int c,int t){
	::c=c;
}
vector<int>perm(int n){
	if(n<=10) return sa::perm(n);
	if(c==9||c==10) return sb::perm(n);
	return sc::perm(n);
}

