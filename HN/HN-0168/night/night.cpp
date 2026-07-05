#include<bits/stdc++.h>
using namespace std;
const int N=3e5+5;
void rd(int &x){
	x=0;char c=getchar();
	while(c>'9'||c<'0')c=getchar();
	while(c<='9'&&c>='0')x=x*10+c-'0',c=getchar();
}
int a[N],b[N];
int Ans[N],wk[N];
int n,m,ans,sum=0;
bool check(){
	deque<int>dq;
	for(int i=1;i<=n;i++)dq.push_back(a[i]);
	int x,y;
	for(int i=1;i<=n-m;i++)
		if(wk[i]==1){
			x=dq.front(),dq.pop_front(),
			y=dq.front(),dq.pop_front(),
			dq.push_back(x^y);
		}
		else{
			x=dq.back(),dq.pop_back(),
			y=dq.back(),dq.pop_back(),
			dq.push_front(x^y);	
		}
	for(int i=1;i<=m;i++)
		if(dq[i-1]!=b[i])return false;
	return true;
}
int cnt=0;
void dfs(int x){
	if(ans)return ;
	cnt++;
	if(x>n-m){
		if(check()){
			ans=1;
			for(int i=1;i<=n-m;i++)Ans[i]=wk[i];
		}
		return ;
	}
	wk[x]=1;
	dfs(x+1);
	wk[x]=2;
	dfs(x+1);
	return ;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	int cid,t;rd(cid),rd(t);
	while(t--){
		rd(n),rd(m);
		sum=0;
		for(int i=1;i<=n;i++)rd(a[i]),sum^=a[i];
		for(int i=1;i<=m;i++)rd(b[i]);
		if(m==1){
			cout<<(sum==b[1]?"Yes\n":"No\n");
			continue;
		}
		for(int i=1;i<=m;i++)sum^=b[i];
		if(sum){
			cout<<"No\n";
			continue;
		}
		ans=0;
		dfs(1);
		if(ans){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<Ans[i]<<" ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	return 0;
}