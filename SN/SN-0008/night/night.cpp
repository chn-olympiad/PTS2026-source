#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=20;
int a[N],n,m,b[N],c[N],len;
void work(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	int ans=-1,k=n-m;
	for(int s=0;s<(1<<k);s++){
		for(int i=1;i<=n;i++)c[i]=a[i];
		len=n;int ts=s;
		for(int j=1;j<=k;j++){
			if(ts&1){
				int p=c[len]^c[len-1];
				for(int i=len-1;i>=2;i--)c[i]=c[i-1];
				c[1]=p;
			}
			else{
				int p=c[1]^c[2];
				for(int i=2;i<=len-1;i++)c[i-1]=c[i+1];
				c[len-1]=p;
			}
			--len;ts/=2; 
			
		}
		int ok=1;
		for(int i=1;i<=m;i++)
		if(c[i]!=b[i])ok=0;
		if(ok){
			ans=s;
			break;
		}
	}
	if(ans==-1)cout<<"No\n";
	else {
		cout<<"Yes\n";
		for(int i=1;i<=k;i++){
			cout<<(ans&1)+1<<' ';
			ans/=2;
		}
		cout<<"\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cid,T;cin>>cid>>T;
	while(T--)work();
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

0 1
6 1
1 2 3 4 5 6
0
*/
