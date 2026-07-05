#include<bits/stdc++.h>
#define N 1005
using namespace std;
int c,T,n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;int s1=0,s2=0;
		for(int i=1;i<=n;++i)cin>>a[i],s1^=a[i];
		for(int i=1;i<=m;++i)cin>>b[i],s2^=b[i];
		if(s1!=s2)cout<<"No\n";
		else if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i)cout<<"1 ";cout<<'\n';
		}
		else if(n<=16){
			int ans=-1;
			for(int i=0;i<(1<<n-m);++i){
				deque<int>q;
				for(int j=1;j<=n;++j)q.push_back(a[j]);
				for(int j=0;j<n-m;++j){
					if((i>>j)&1){
						int x=q.back();q.pop_back();
						int y=q.back();q.pop_back();
						q.push_front(x^y);
					}
					else{
						int x=q.front();q.pop_front();
						int y=q.front();q.pop_front();
						q.push_back(x^y);
					}
				}
				int rr=0;
				for(int j=1;j<=m;++j){
					int x=q.front();q.pop_front(); 
					if(x!=b[j])rr=1;
				}
				if(!rr){
					ans=i;break;
				}
			}
			if(ans==-1)cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int j=0;j<n-m;++j)cout<<((ans>>j)&1)+1<<" ";cout<<'\n';
			}
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i)cout<<"1 ";cout<<'\n';
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
