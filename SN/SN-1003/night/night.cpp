/*
SN-1003 邓宇辰 西北工业大学附属中学 
*/
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010;
int c,T;
int n,m;
int a[N],b[N];
int ans[N];
int fl;
void dfs(int stp,deque<int> q){
	if(fl==1) return;
	if(stp==n-m){
		int flag=1;
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i]){
				flag=0;
				break;
			}
			q.pop_front();
		}
		if(flag){
			fl=1;
			cout<<"Yes\n";
			for(int i=1;i<=stp;i++){
				cout<<ans[i]<<" ";
			}
			cout<<"\n";
		}
		return;
	}
	stp++;
	int fa=q.front();q.pop_front();
	int fb=q.front();q.pop_front();
	ans[stp]=1;
	q.push_back(fa^fb);
	dfs(stp,q);
	q.pop_back();
	q.push_front(fb);
	q.push_front(fa);
	int ba=q.back();q.pop_back();
	int bb=q.back();q.pop_back();
	ans[stp]=2;
	q.push_front(ba^bb);
	dfs(stp,q);
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) ans[i]=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int j=1;j<=m;j++) cin>>b[j];
		if(m>n){
			cout<<"No\n";
			continue;
		}
		if(m==n){
			int flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=0;
					break;
				}
			}
			if(flag==1) cout<<"Yes\n\n";
			else cout<<"No\n";
			continue;
		}
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
		if(n-m>25){
			cout<<"No\n";
			continue;
		}
		deque<int> q;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		fl=0;
		dfs(0,q);
		if(!fl) cout<<"No\n";
	}
	return 0;
}

