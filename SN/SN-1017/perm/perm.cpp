#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int C,T;

void init(int c,int t){
	C=c,T=t;
	return ;
}

namespace calc1{
	const int maxn=3e4+5;
	int ans[maxn],vis[maxn];
	vector<int> aans;
	queue<int> p;
	int t[maxn][2];
	int tt[maxn];
	
	std::vector<int> work(int n){
		for (int i=1;i<=n;i++)	ans[i]=vis[i]=tt[i]=0;
		aans.clear();
		while (p.size()>0)	p.pop();
		int l=0,r=n-1,p0=0;
		while (l<=r){
			int mid=(l+r)>>1;
			if (query(0,mid)){
				r=mid-1;
				p0=mid;
			}
			else	l=mid+1;
		}
		for (int i=0;i<=p0;i++)	t[i][1]=query(i,n-1);
		for (int i=p0;i<=n-1;i++)	t[i][0]=query(0,i);
		int mex=t[p0][0];
		ans[p0]=0;
		for (int i=p0;i<=n-1;i++){
			if (t[i][0]!=mex){
				ans[i]=mex;
				vis[mex]=1;
				mex=t[i][0];
			}
			tt[i]=mex;
		}
//		for (int i=0;i<=n-1;i++)	cout<<ans[i]<<" ";cout<<"\n";
		mex=t[p0][1];
		for (int i=p0-1;i>=0;i--){
			if (t[i][1]!=mex){
				ans[i]=mex;
				vis[mex]=1;
				mex=t[i][1];
			}
			tt[i]=mex;
		}
//		for (int i=0;i<=n-1;i++)	cout<<ans[i]<<" ";cout<<"\n";
		for (int i=1;i<=n-1;i++) if (vis[i]==0){
			int flag=0;
			for (int j=p0-1;j>=0;j--){
				if (ans[j]==0&&tt[j]<i){
					flag=1;
					ans[j]=i;
					break;
				}
			}
			if (flag==0){
				for (int j=p0+1;j<=n-1;j++){
					if (ans[j]==0&&tt[j]<i){
						flag=1;
						ans[j]=i;
						break;
					}
				}	
			}
		}
		for (int i=0;i<=n-1;i++)	aans.push_back(ans[i]);
//		for (int i=0;i<=n-1;i++)	cout<<ans[i]<<" ";cout<<"\n";
		return aans;
	}
}

namespace calc3{
	const int maxn=3e4+5;
	int ans[maxn],vis[maxn];
	vector<int> aans;
	queue<int> p;
	
	std::vector<int> work(int n){
		for (int i=1;i<=n;i++)	ans[i]=vis[i]=0;
		aans.clear();
		while (p.size()>0)	p.pop();
		ans[0]=0;
		int mex=1;
		for (int i=1;i<=n-1;i++){
			int t=query(0,i);
			if (t!=mex){
				ans[i]=mex;
				vis[mex]=1;
				mex=t;
			}
		}
		for (int i=1;i<=n-1;i++) if (ans[i]==0)	p.push(i);
		for (int i=1;i<=n-1;i++) if (vis[i]==0){
			ans[p.front()]=i;
			p.pop();
		}
		for (int i=0;i<=n-1;i++)	aans.push_back(ans[i]);
		return aans;
	}
}

namespace calc4{
	const int maxn=3e4+5;
	int ans[maxn],vis[maxn];
	vector<int> aans;
	
	std::vector<int> work(int n){
		for (int i=0;i<=n-1;i++)	vis[i]=ans[i]=0;
		aans.clear();
		for (int i=0;i<n-1;i++){
			int t=query(0,i);
			ans[i+1]=t;
			vis[t]=1;
		}
		int cnt=0;
		for (int i=n-1;i>=1;i--) if (vis[i]==0)
			ans[cnt++]=i;	
		for (int i=0;i<=n-1;i++)	aans.push_back(ans[i]);
		return aans;
	}
}

std::vector<int> perm(int n){
	if (9<=C&&C<=10)	return calc3::work(n);
	else if (11<=C&&C<=12) return calc4::work(n);
	else	return calc1::work(n);
}
