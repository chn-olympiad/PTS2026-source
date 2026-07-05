#include<bits/stdc++.h>
#define int long long
#define N 3005
using namespace std;
int a[N];
int dp[N];
int ans[N];
int f[N];
int b[N];
bool pan(int x,int y){
    for(int i=x;i<=y;i++){
        if(b[i]!=a[i-x+1])return 0;
    }
    return 1;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        int n,k1;
        cin>>n>>k1;
        for(int i=1;i<N;i++){
            f[i]=0;
            dp[i]=0;
            ans[i]=1e9;
        }
        bool flag0=0,flag1=0;
        for(int i=1;i<=n;i++){
            char p;
            cin>>p;
            a[i]=p-'0';
            if(a[i]==0)flag0=1;
            if(a[i]==1)flag1=1;
        }
        if(!(flag0==1&&flag1==0)){
            bool f=0;
            for(int i=1;i<=15;i++){
                for(int k=0;k<(1<<i);k++){
                    for(int j=0;j<i;j++){
                        if((k&(1<<j))){
                            b[j+1]=1;
                        }else{
                            b[j+1]=0;
                        }
                    }
//                    for(int j=1;j<=i;j++){
//                        cout<<b[j];
//                    }
//                    cout<<endl;
                    int mmax=0,cnt=0;
                    bool pp=0;
                    for(int j=1;j+n-1<=i;j++){
                        if(pan(j,j+n-1))pp=1;
                    }
                    if(pp==1){
//                        for(int j=1;j<=i;j++){
//                            cout<<b[j];
//                        }
//                        cout<<endl;
                        int h=0;
                        int ans=0;
                        for(int j=1;j<=i;j++){
                            bool hh=0;
                            for(int k=j;k<=i;k++){
                                if(k-j+1<=n&&b[k]<a[k-j+1]){
                                    //cout<<"j:"<<j<<" "<<i-j+1<<endl;
                                    ans+=(i-j+1);
                                    break;
                                }
                                if(k-j+1>n){
                                    //cout<<"j:"<<j<<" "<<k-j<<endl;
                                    ans+=(k-j);
                                    break;
                                }else if(b[k]>a[k-j+1]){
                                    //cout<<"j:"<<j<<" "<<k-j<<endl;
                                    ans+=(k-j);
                                    break;
                                }else if(k==i){
                                    //cout<<"j:"<<j<<" "<<k-j+1<<endl;
                                    ans+=(k-j+1);
                                    break;
                                }
                            }
                        }
                        for(int j=1;j+n-1<=i;j++){
                            if(pan(j,j+n-1))ans--;
                        }
                        //cout<<"ans:"<<ans<<endl;
                        //cout<<"k:"<<k<<endl;
                        if(ans==k1&&f==0){
                            //cout<<"okkkkk!"<<endl;
                            f=1;
                            for(int j=1;j<=i;j++){
                                cout<<b[j];
                            }
                            cout<<endl;
                        }
                    }
                }
            }
            if(f==0){
                cout<<"Impossible"<<endl;
            }
            continue;
        }
        for(int l=1;l<=3000;l++){
            for(int j=1;j<=min(n-1,l);j++){
                dp[l]+=l-j+1;
            }
        }
        /*
        for(int i=1;i<=440;i++){
            cout<<dp[i]<<" ";
        }*/
        //return 0;
        if(flag0==1&&flag1==0){
            //cout<<"ok36"<<endl;
            for(int i=1;i<=k1;i++){
                for(int l=1;l<=500;l++){
                    if(dp[l]>i)continue;
                    if(dp[l]==i){
                        if(ans[i-dp[l]]+l<ans[i])f[i]=l;
                        ans[i]=min(ans[i],ans[i-dp[l]]+l);
                    }else if(dp[l]<i){
                        if(ans[i-dp[l]]+l+1<ans[i])f[i]=l;
                        ans[i]=min(ans[i],ans[i-dp[l]]+l+1);
                    }
                }
            }
            //cout<<"ok:"<<48<<endl;
            bool ff=0;
            int mmin=1e9;
            int lst=-1;
            for(int l=n;l<=3000;l++){
                if(dp[l]<=k1&&ans[k1-dp[l]]!=1e9){
                    ff=1;
                    if(k1-dp[l]==0){
                        if(l<mmin){
                            mmin=l;
                            lst=l;
                        }
                    }else{
                        if(l+ans[k1-dp[l]]+1<mmin){
                            mmin=l+1+ans[k1-dp[l]];
                            lst=l;
                        }
                    }
                }
            }
            //cout<<dp[1]<<" "<<dp[4]<<endl;
            //cout<<"ok:"<<73<<endl;
            if(ff==0){
                cout<<"Impossible"<<endl;
            }else{
                //cout<<lst<<" "<<dp[lst]<<endl;
                for(int i=1;i<=lst;i++){
                    cout<<0;
                }
                if(k1!=dp[lst]){
                    cout<<1;
                    int g=k1-dp[lst];
                    while(g!=0){
                        int h=f[g];
                        for(int i=1;i<=f[g];i++)cout<<0;
                        g-=dp[f[g]];
                        if(g==0){
                            cout<<endl;
                            break;
                        }
                        cout<<1;
                    }
                }else{
                    cout<<endl;
                }
            }
        }
    }
    return 0;
}
/*
0 1
3 9
101
*/
