#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;

int cc,t,n,k,a[N],b,c[N];
string s;

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>cc>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(cc>=4 && cc<=6){
            if(n*(n+1)/2-1>k) cout<<"Impossible\n";
            int p=n;
            while((p+1+p+2-(n-1))*(n-1)/2<=k) p++;
            while(k){
                for(int i=1;i<=p;i++) cout<<0;
                if(p>=n) k-=(p+p+1-(n-1))*(n-1)/2;
                else k-=(1+p)*p/2;
                if(k==0) break;
                cout<<1;
                while(p>=n && (p+p+1-(n-1))*(n-1)/2>k) p--;
                while(p<n && (1+p)*p/2>k) p--;
            }
            cout<<"\n";
        }else{
            for(int i=0;i<n;i++){
                b+=(1<<i)*(s[i]-'0');
                a[i+1]=s[i]-'0';
            }
            int pp=0;
            for(int p=1;p<=15;p++){
                for(int i=0;i<(1<<p);i++){
                    int sum=0,su=0;
                    for(int j=1;j<=p;j++){
                        if((i>>(j-1))&1) c[j]=1;
                        else c[j]=0;
                    }
                    for(int l=1;l<=p;l++){
                        for(int r=l;r<=p;r++){
                            int j;
                            for(j=1;j<=min(r-l+1,n);j++){
                                if(a[j]!=c[j+l-1]) break;
                            }
                            if(j<=min(r-l+1,n)){
                                if(a[j]>c[j+l-1]) sum++;
                            }else{
                                if(r-l+1<n) sum++;
                                else su=1;
                            }
                        }
                    }
                    if(sum==k && su){
                        pp=1;
                        for(int j=1;j<=p;j++) cout<<c[j];
                        cout<<"\n";
                        break;
                    }
                    //cout<<i<<" "<<sum<<endl;
                }
                if(pp==1) break;
            }
            if(pp==0) cout<<"Impossible\n";
        }
    }

    return 0;
}
