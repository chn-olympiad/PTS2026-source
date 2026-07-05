#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
//#define int long long
const int N=3e4+5;
void init(int c,int t){
    return;
}
int qq(int l,int r){
    return query(l-1,r-1);
}
int ans[N];
bool vis[N];
vector<int> tmp;
struct node{
	int l,r,mx;
}s[N];
vector<int> perm(int nn){
	int n=nn;
    for(int i=0;i<=n+1;i++)
        vis[i]=0,ans[i]=-114514;
    int l=1,r=n,pre=-1;
	while(r>1){
		int now=qq(1,r-1);
		if(now!=pre){
			ans[r]=now;
			vis[now]=1;
		}
		r--;
		pre=now;
		if(now==0)
			break;
	}
	pre=-1;
	while(l<=r){
		int now=qq(l+1,n);
		if(now!=pre){
			ans[l]=now;
			vis[now]=1;
		}
		l++;
		pre=now;
		if(now==0)
			break;
	}
    tmp.clear();
    int cnt=0;
    ans[0]=0,ans[n+1]=0;
    for(int i=1,j=0;i<=n;i++){
		if(ans[i]>=0)
			continue;
		if(ans[i-1]>=0&&ans[i]<0)
			s[++cnt].l=i;
		if(ans[i]<0&&ans[i+1]>=0)
			s[cnt].r=i,s[cnt].mx=max(ans[s[cnt].l-1],ans[i+1]);
    }
	sort(s+1,s+cnt+1,[&](node a,node b){
		return a.mx>b.mx;
	});
	for(int i=1,j=n-1;i<=cnt;i++){
		while(vis[j])
			j--;
//		cout<<i<<' '<<s[i].l<<' '<<s[i].r<<' '<<s[i].mx<<'\n';
		for(int x=s[i].l;x<=s[i].r;x++){
			while(vis[j])
				j--;
			ans[x]=j;
			vis[j]=1;
		}
	}
	for(int i=1;i<=n;i++)
		tmp.push_back(ans[i]);
//	for(int x:tmp)
//		cout<<x<<' ';
    return tmp;
}
