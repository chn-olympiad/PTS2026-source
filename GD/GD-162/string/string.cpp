#include<bits/stdc++.h>
using namespace std;
#define ll long long
//#define pii pair<ll,ll>
const ll N=2007;
char c;
//pii lst[N][N][2];
ll a[N],b[N];
//bool f[N][N][2];
ll n,m,k,q,cnt,opt,res,sum,ans,tot,mx=-1e9,l,r,mid,x,y,z;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>opt>>q;
	while(q--){
		cin>>n>>m;
		for(ll i=1;i<=n;i++)cin>>c,a[i]=c-'0';
		if(opt<=3){
			bool fl=0;
			for(ll i=n;i<=15;i++){
				for(ll j=0;j<(1<<i);j++){
					ll sum=0,cnt=0;
					for(ll k=0;k<i;k++)b[k+1]=((j>>k)&1);
					for(ll k=1;k<=i-n+1;k++){
						bool fll=1;
						for(ll l=k;l<=k+n-1&&fll;l++){
							if(a[l-k+1]!=b[l])fll=0;
						}
						if(fll){
							cnt=1;break;
						}
					}
					if(!cnt)continue;
					for(ll k=1;k<=i;k++){
						ll bg=0;
						for(ll l=k,pos=1;l<=i;l++,pos++){
							//cout<<l<<" "<<b[l]<<"\n";
							if(bg||(pos<=n&&(a[pos]>b[l]||(pos!=n&&a[pos]==b[l]))))sum++;//,cout<<k<<" "<<l<<"\n";
							else break;
							if(a[pos]!=b[l])bg=1;
						}
					}
					if(sum==m){
						for(ll k=1;k<=i;k++)cout<<b[k];
						cout<<"\n",fl=1;break;
					}
				}
				if(fl)break;
			}
			if(!fl)cout<<"Impossible\n";
		}
//		else if(opt<=6){
//			f[0][0]=1;
//			for(int i=1;i<=1e3;i++){
//				for(int j=0;j<=m;j++)f[i][j]=0;
//				f[i][0]=1;
//				for(int j=1;j<=m;j++){
//					for(int k=max(i-70,0);k<j;k++)
//				}
//			}
//		}
		else cout<<"Impossible\n";
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
