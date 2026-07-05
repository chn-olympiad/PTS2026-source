#include <bits/stdc++.h>
using namespace std;
#define int long long
int id,T,n,m;
int a[1010],b[1010],c[10],s[1010],ans[1010],d[1010];
int dp[1010][1010];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>id>>T;
    for(int _=1;_<=T;_++){
        cin>>n>>m;
        for(int x=1;x<=n;x++){
            cin>>a[x];
            s[x]=s[x-1]^a[x];
        }
        for(int x=1;x<=m;x++)cin>>b[x];
        if(m==1){
            int tot=0;
            for(int x=1;x<=n;x++)tot^=a[x];
            if(tot==b[1]){
                cout<<"Yes\n";
                for(int x=1;x<n;x++)cout<<1<<' ';
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
        else if(m==2){
            int sd=0;
            for(int l=1;l<=n;l++){
                for(int r=l;r<=n;r++){
                    if(abs(l-1-(n-r))%3==0||(r-l+1)%3==0)continue;
                    int t1=l-1-(n-r),t2=(r-l+1),s1=(s[r]^s[l-1]),s2=s[n]^s1,op=0;
                    if(t1<0)t1=t1%3+3;
                    if(t1%3==1)op=1;
                    else op=2;
                    if(t2%3==2)op=3-op;
                    if(op==1&&b[1]==s2&&b[2]==s1){
                        cout<<"Yes\n";
                        int ll=l-1,rr=n-r;
                        while(ll+rr>1){
                            if(ll>=rr){
                                cout<<1<<' ';
                                ll-=2,rr++;
                            }
                            else{
                                cout<<2<<' ';
                                rr-=2,ll++;
                            }
                        }
                        if(t1%3==2){
                            for(int x=1;x<r-l+1;x++){
                                if(x%3>=1)cout<<1<<' ';
                                else cout<<2<<' ';
                            }
                        }
                        else{
                            for(int x=1;x<r-l+1;x++){
                                if(x%3>=1)cout<<2<<' ';
                                else cout<<1<<' ';
                            }
                        }
                        cout<<'\n';
                        sd=1;
                    }
                    else if(op==2&&b[1]==s1&&b[2]==s2){
                        cout<<"Yes\n";
                        int ll=l-1,rr=n-r;
                        while(ll+rr>1){
                            if(ll>=rr){
                                cout<<1<<' ';
                                ll-=2,rr++;
                            }
                            else{
                                cout<<2<<' ';
                                rr-=2,ll++;
                            }
                        }
                        if(t1%3==2){
                            for(int x=1;x<r-l+1;x++){
                                if(x%3>=1)cout<<1<<' ';
                                else cout<<2<<' ';
                            }
                        }
                        else{
                            for(int x=1;x<r-l+1;x++){
                                if(x%3>=1)cout<<2<<' ';
                                else cout<<1<<' ';
                            }
                        }
                        cout<<'\n';
                        sd=1;
                    }
                    if(sd==1)break;
                }
                if(sd==1)break;
            }
            if(sd==0){
                cout<<"No\n";
            }
        }
        else if(n<=16&&m<=16){
            if(n==m){
                int ok=1;
                for(int x=1;x<=n;x++){
                    if(a[x]!=b[x])ok=0;
                }
                if(ok==1)cout<<"Yes\n\n";
                else cout<<"No\n";
            }
            int sd=0;
            for(int y=0;y<(1<<(n-m));y++){
                for(int x=0;x<n-m;x++){
                    ans[x]=((y>>x)&1);
                }
                for(int x=n*2;x<n*3;x++)d[x]=a[x-n*2+1];
                int l=n*2,r=n*3-1;
                for(int x=0;x<n-m;x++){
                    if(ans[x]==0){
                        r++;
                        d[r]=(d[l]^d[l+1]);
                        l+=2;
                    }
                    else{
                        l--;
                        d[l]=(d[r]^d[r-1]);
                        r-=2;
                    }
                }
                int ok=1;
                for(int x=l;x<=r;x++){
                    if(d[x]!=b[x-l+1])ok=0;
                }
                if(ok==1){
                    cout<<"Yes\n";
                    for(int x=0;x<n-m;x++)cout<<ans[x]+1<<' ';
                    cout<<'\n';
                    sd=1;
                    break;
                }
            }
            if(sd==0){
                cout<<"No\n";
            }
        }
        else{
            cout<<"No\n";
        }
    }
}