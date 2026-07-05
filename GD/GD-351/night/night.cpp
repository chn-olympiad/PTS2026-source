#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int const maxn=500;
int C,T;
int n,m,k;
int a[maxn+1];
int b[maxn+1];
int c[maxn+1];
int fl;
int tot;
deque<int>qu;
int rp;
void dfs(int u){
	if(fl||tot>10000000/T){
		return;
	}
	if(u>k){
		deque<int>pu=qu;
		for(int i=1;i<=m;i++){
			if(pu.front()!=b[i]){
				return;
			}
			pu.pop_front();
		}
		fl=1;
		return;
	}
	tot++;
	int c1,c2,sp;
	c[u]=2;
	c1=qu.back();
	qu.pop_back();
	c2=qu.back();
	qu.pop_back();
	qu.push_front(c1^c2);
	sp=0;
	for(int i=1;i<=m;i++){
		if((c1^c2)==b[i]){
			sp=1;
			break;
		}
	}
	rp+=sp;
	dfs(u+1);
	rp-=sp;
	qu.pop_front();
	qu.push_back(c2);
	qu.push_back(c1);
	if(fl){
		return;
	}
	c[u]=1;
	c1=qu.front();
	qu.pop_front();
	c2=qu.front();
	qu.pop_front();
	qu.push_back(c1^c2);
	sp=0;
	for(int i=1;i<=m;i++){
		if((c1^c2)==b[i]){
			sp=1;
			break;
		}
	}
	rp+=sp;
	dfs(u+1);
	rp-=sp;
	qu.pop_back();
	qu.push_front(c2);
	qu.push_front(c1);
	if(fl){
		return;
	}
}
void sol(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i+n]=a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
		b[i+m]=b[i];
	}
	int sa=0;
	for(int i=1;i<=n;i++){
		sa^=a[i];
	}
	int sb=0;
	for(int i=1;i<=m;i++){
		sb^=b[i];
	}
	if(sa!=sb){
		cout<<"No\n";
		return;
	}
	k=n-m;
	if(m==1){
		cout<<"Yes\n";
		for(int i=1;i<=k;i++){
			cout<<"1 ";
		}
		cout<<"\n";
		return;
	}
	if(m-k>m){
		cout<<"No\n";
		return;
	}
	fl=0;
	tot=0;
	rp=1;
	qu.clear();
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			if(a[i]==b[j]){
				rp++;
				break;
			}
		}
	}
	for(int i=1;i<=n;i++){
		qu.push_back(a[i]);
	}
	dfs(1);
	if(fl){
		cout<<"Yes\n";
		for(int i=1;i<=k;i++){
			cout<<c[i]<<" ";
		}
		cout<<"\n";
		return;
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>C>>T;
	for(int tt=1;tt<=T;tt++){
		sol();
	}
	
	
	return 0;
}
