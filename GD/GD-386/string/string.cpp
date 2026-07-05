#include<iostream>
#include<cstring>
#define int long long
#define endl "\n"
using namespace std;
int c,T;
namespace subtask1{
	const int N=20;
	int a[N],b[N];
	void solve(){
		int n,K;
		cin>>n>>K;
		for(int i=1;i<=n;i++){
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		a[n+1]=-1;
		int ans=0;
		bool yes=false;
		for(int len=n;len<=15;len++){
			for(int i=0;i<(1<<len);i++){
				for(int j=0;j<len;j++)b[j+1]=(i>>j)&1;
				bool can=false;
				for(int j=1;j+n-1<=len;j++){
					bool p=true;
					for(int k=1;k<=n;k++)if(b[j+k-1]!=a[k])p=false;
					if(p){
						can=true;
						break;
					}
				}
				if(!can)continue;
				int cnt=0;
				for(int j=1;j<=len;j++){
					for(int k=j;k<=len;k++){
						if(b[k]<a[k-j+1]){
							cnt+=len-j+1;
//							cout<<len-j+1<<"ss"<<endl;
							break;
						}
						if(b[k]>a[k-j+1]){
							cnt+=k-j;
							break;
						}
						if(k-j+1==n){
							cnt+=n-1;
							break;
						}
						if(k==len)cnt+=len-j+1;
					}
//					cout<<j<<" "<<cnt<<endl;
				}
//				cout<<cnt<<endl;
//				for(int i=1;i<=len;i++)cout<<b[i];
//				cout<<endl;
				if(cnt==K){
					yes=true;
					break;
				}
			}
			if(yes){
				ans=len;
				break;
			}
		}
		if(yes){
			for(int i=1;i<=ans;i++)cout<<b[i];
			cout<<endl;
		}
		else cout<<"Impossible"<<endl;
	}
}
namespace subtask2{
	const int N=105,M=3005;
	int a[N],f[M][2],id1[M][2],id2[M][2],id3[M][2];
	void print(int x,int y){
		if(!x)return;
		for(int i=1;i<=id3[x][y];i++)cout<<0;
		if(id1[x][y])cout<<1;
		print(id1[x][y],id2[x][y]);
	}
	void solve(){
		int n,k;
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		if(n==1){
			cout<<"Impossible"<<endl;
			return;
		}
		memset(f,0x3f,sizeof(f));
		f[0][0]=-1;
		for(int i=1;;i++){
			int s;
			if(i<n)s=i*(i+1)/2;
			else s=(n-1)*n/2+(i-n+1)*(n-1);
			if(s>k)break;
			for(int j=s;j<=k;j++){
				if(i<n){
					if(f[j][0]>f[j-s][0]+i+1)id1[j][0]=j-s,id2[j][0]=0,id3[j][0]=i,f[j][0]=f[j-s][0]+i+1;
				}
				if(i>=n && f[j][1]>f[j-s][0]+i+1)id1[j][1]=j-s,id2[j][1]=0,id3[j][1]=i,f[j][1]=f[j-s][0]+i+1;
				if(f[j][1]>f[j-s][1]+i+1)id1[j][1]=j-s,id2[j][1]=1,id3[j][1]=i,f[j][1]=f[j-s][1]+i+1;
			}
		}
		if(f[k][1]>=1e9){
			cout<<"Impossible"<<endl;
			return;
		}
		print(k,1);
		cout<<endl;
	}
}
void solve(){
	if(1<=c && c<=3)subtask1::solve();
	else subtask2::solve();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	while(T--)solve();
}
