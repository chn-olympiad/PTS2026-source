#include <bits/stdc++.h>
using namespace std;
const int MAXN=250+5;
int ID,T,n,m,a[MAXN],b[MAXN],cnt,f;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>ID>>T;
	while(T--){
		f=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(ID==3){
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<1<<' ';
				cout<<'\n'; 
			}else cout<<"No\n";
			continue;
		}
	}
	return 0;
}