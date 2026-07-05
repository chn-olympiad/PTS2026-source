#include<iostream>
#define int long long
#define endl "\n"
using namespace std;
const int N=255;
int a[N],b[N],c[N],st[N],d[N];
void solve(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	int ansa=0,ansb=0;
	for(int i=1;i<=n;i++)ansa^=a[i];
	for(int i=1;i<=m;i++)ansb^=b[i];
	if(ansa!=ansb){
		cout<<"No"<<endl;
		return;
	}
	if(m==1){
		cout<<"Yes"<<endl;
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<endl;
		return;
	}
	bool can=false;
	for(int i=0;i<(1<<(n-m));i++){
		for(int j=1;j<=n;j++)c[j]=a[j];
		int top=0,now=n;
		for(int j=0;j<n-m;j++){
			int x=(i>>j)&1;
			st[++top]=x+1;
			if(x==0){
				int e=0;
				for(int i=3;i<=now;i++)d[++e]=c[i];
				d[++e]=c[1]^c[2];
				now--;
			}
			else{
				int e=0;
				d[++e]=c[now]^c[now-1];
				for(int i=1;i<=now-2;i++)d[++e]=c[i];
				now--;
			}
			for(int k=1;k<=now;k++)c[k]=d[k];
		}
		bool yes=true;
		for(int j=1;j<=m;j++)if(c[j]!=b[j])yes=false;
		if(yes){
			can=true;
			break;
		}
	}
	if(can){
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)cout<<st[i]<<" ";
		cout<<endl;
	}
	else cout<<"No"<<endl;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	int c,T;
	cin>>c>>T;
	while(T--)solve();
}
