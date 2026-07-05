#include<bits/stdc++.h>
#include<ctime>
using namespace std;
int c,t,n,k,ans,f[2005],g[2005];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c<=3){
		while(t--){
			int x=0,la=1;char y;
			cin>>n>>k;
			for(int i=1;i<=n;i++){
				cin>>y;
				x=x*2+y-'0';
			}
			for(int i=n;i<=15;i++){
				int ck=0;
				for(int j=0;j<(1<<i);j++){
					int gh=1;
					for(int k=0;k<=i-n;k++){
						if(((j>>k)&((1<<n)-1))==x)gh=0;
					}
					if(gh)continue;
					int s=0;
					for(int k=0;k<i;k++)for(int l=k+1;l<=i;l++){
						int p=((j&((1<<l)-1))>>k),q=x;
						if(l-k>n)q=(x<<(l-k-n));
						else p=(p<<(n+k-l));
						if(p<q)s++;
						else if(p==q&&n>(l-k))s++;
					}
					if(s==k){
						int a[19];
						for(int l=0;l<i;l++)a[i-l]=((j>>l)&1);
						for(int l=1;l<=i;l++)cout<<a[l];
						cout<<"\n";ck=1;break;
					}
				}
				if(ck){
					la=0;
					break;
				}
			}
			if(la)cout<<"Impossible\n";
		}
		return 0;
	}
	if(c<=6){
		while(t--){
			char x;int p=1e9,q;
			cin>>n>>k;
			for(int i=1;i<=2000;i++)f[i]=1e9;
			for(int i=1;i<n;i++)for(int j=i*(i+1)/2;j<=2000;j++)if(f[j]>f[j-(i+1)*i/2]+1+i)f[j]=f[j-(i+1)*i/2]+1+i,g[j]=j-(i+1)*i/2;
			for(int i=1;i<=n;i++)cin>>x;
			if(n*(n+1)/2-1>k||(n==1&&k!=0)){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;i++)cout<<0;
			k-=(n*(n+1)/2-1);
			for(int i=0;i<=k/(n-1);i++)if(p>i+f[k-i*(n-1)])p=i+f[k-i*(n-1)],q=i;
			for(int i=1;i<=q;i++)cout<<0;
			k-=q*(n-1);
			while(k){
				cout<<1;
				for(int i=1;i<=(sqrt((k-g[k])*8+1)-0.999)/2;i++)cout<<0;
				k=g[k];
			}
			cout<<"\n";
		}
		return 0;
	}
}
