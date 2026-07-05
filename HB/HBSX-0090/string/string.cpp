#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,t,n[10],k[10],a[2005];
string s[10];
signed main(){
	//freopen("string.in","r",stdin);
	//freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    for(ll i=1;i<=t;i++){
		cin>>n[i]>>k[i]>>s[i];
	}
	if(c>=4 && c<=6){
		for(ll i=1;i<=t;i++){
			int zhi=0;
			if((n[i]*(n[i]+1))/2-1>k[i]){
				cout<<"Impossible"<<'\n';
				continue;
			}
			int maxn;
            for(int j=n[i];1;j++){
                ll x=((2*j+2-n[i])*(n[i]-1))/2;
                a[j]=x;
                if(x==k[i]){
                    for(int l=1;l<=j;l++) cout<<0;
                    cout<<'\n';
                    zhi++;
                    break;
                }
                else if(x>k[i]){
					maxn=j-1;
                    break;                
                }
            }
            ll sum=a[maxn];
            for(int j=1;j<maxn;j++) a[j]=(j*(j+1))/2;
            if(zhi==0){
				while(sum<k[i]){
					for(int l=1;l<=maxn;l++) cout<<0;
					cout<<1;
					for(int l=maxn;l>0;l--) if(a[l]<=k[i]-sum){
						sum+=a[l];
						maxn=l;
						break;
					}
				}
				cout<<0;
			}
        }
	}
	if(c>=10 && c<=12){
		for(ll i=1;i<=t;i++){
			ll znum=0;
			for(ll j=0;j<n[i];j++) if(s[i][j]=='0') znum++;
			if((znum*(znum+1))/2+n[i]-znum-1>k[i]){
				cout<<"Impossible"<<'\n';
				continue;
			}
		}
	}

	return 0;
}
