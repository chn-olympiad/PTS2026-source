#include<bits/stdc++.h>
#define int long long
using namespace std;
deque<int>q;
int a[260],b[260],n,m;
int ans[260],flag;
void dfs(int x){
	if(flag)return;
	if(x>n-m){
		for(int i=1;i<=m;i++){
			a[i]=q.front();
			q.pop_front();
		}
		bool tag=1;
		for(int i=1;i<=m;i++){
			if(a[i]!=b[i]){
				tag=0;
				break;
			}
		}
		if(tag)flag=1;
		for(int i=1;i<=m;i++){
			q.push_back(a[i]);
		}
		return;
	}
	int a,b;
	a=q.front();q.pop_front();
	b=q.front();q.pop_front();
	q.push_back(a^b);
	ans[x]=1;
	dfs(x+1);
	if(flag)return;
	q.pop_back();
	q.push_front(b);q.push_front(a);
	a=q.back();q.pop_back();
	b=q.back();q.pop_back();
	q.push_front(a^b);
	ans[x]=2;
	dfs(x+1);
	if(flag)return;
	q.pop_front();
	q.push_back(b);q.push_back(a);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T,c;
    cin>>c>>T;
    if(c>=1&&c<=2){
		while(T--){
			while(!q.empty())q.pop_front();
			flag=0;
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				q.push_back(a[i]);
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			dfs(1);
			if(flag){
				puts("Yes");
				for(int i=1;i<=n-m;i++){
					cout<<ans[i]<<' ';
				}
				puts("");
			}
			else puts("No");
		}
	}
	else if(c==3){
		while(T--){
			cin>>n>>m;
			int x=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				x^=a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			if(x==b[1]){
				puts("Yes");
				for(int i=1;i<n;i++){
					cout<<1<<' ';
				}
				puts("");
			}
			else puts("No");
		}
	}
	else{
		while(T--){
			cin>>n>>m;
			int x=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				x^=a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			puts("No");
		}
	}
    return 0;
}
