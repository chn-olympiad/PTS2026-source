#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int kmaxn=255;
int idT,T;
int n,m,a[kmaxn],b[kmaxn];
int r[40],c[40];
bool ef[kmaxn*3];
int dp[kmaxn][kmaxn][2];
int fr[kmaxn][kmaxn][2];
void Solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    if(n<=16){
        int ans=-1;
        for(int i=0;i<(1<<(n-m));i++){
            for(int j=1;j<=n;j++)r[j]=a[j];
            for(int t=1;t<=(n-m);t++){
                int ed=n-t+1;
                if(i&(1<<(t-1))){//2
                    c[1]=r[ed]^r[ed-1];
                    for(int u=2;u<ed;u++){
                        c[u]=r[u-1];
                    }
                    for(int u=1;u<ed;u++)r[u]=c[u];
                }else{
                    c[ed-1]=r[1]^r[2];
                    for(int u=1;u<ed-1;u++)c[u]=r[u+2];
                    for(int u=1;u<ed;u++)r[u]=c[u];
                }
            }
            bool tp=1;
            for(int j=1;j<=m;j++)if(r[j]!=b[j])tp=0;
            if(tp)ans=i;
        }
        if(ans<0)cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=0;i<n-m;i++)cout<<((ans&(1<<i))?2:1)<<" ";cout<<"\n";
        }
    }else{
        if(m==1){
            int ans=0;
            for(int i=1;i<=n;i++){
                ans^=a[i];
            }
            if(ans!=b[1]){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                for(int i=0;i<n-m;i++)cout<<1<<" ";cout<<"\n";
            }
        }else{
            if(m==2){
                int ans=0;
                for(int i=1;i<=n;i++)ans^=a[i];
                for(int i=1;i<=m;i++)ans^=b[i];
                if(ans){
                    cout<<"No\n";
                    return;
                }
                bool gt=0;
                vector<int>an;
                for(int l=1;l<=n;l++){
                    for(int r=l,up=0;r<=n;r++){//第一个是由[l,r]区间亦或而成
                        if(gt)break;
                        up^=a[r];
                        if(up==b[1]){
                            an.clear();
                            for(int i=1;i<=n;i++){
                                if(i>=l&&i<=r)ef[i+kmaxn]=1;
                                else ef[i+kmaxn]=0;
                            }
                            int L=kmaxn+1,R=kmaxn+n;
                            while(R-L+1>2){
                                if(ef[R]==ef[R-1]){
                                    R-=2;
                                    ef[--L]=ef[R+1];
                                    an.push_back(2);
                                }else{
                                    if(ef[L]==ef[L+1]){
                                        L+=2;
                                        an.push_back(1);
                                        ef[++R]=ef[L-1];
                                    }else{
                                        break;
                                    }
                                }
                            }
                            if(R-L+1==2&&ef[L]==1){
                                cout<<"Yes\n";
                                for(int i:an)cout<<i<<" ";
                                cout<<"\n";gt=1;
                            }
                        }
                    }
                }
                for(int l=1;l<=n;l++){
                    for(int r=l,up=0;r<=n;r++){//第二个是由[l,r]区间亦或而成
                        if(gt)break;
                        up^=a[r];
                        if(up==b[2]){
                            an.clear();
                            for(int i=1;i<=n;i++){
                                if(i>=l&&i<=r)ef[i+kmaxn]=1;
                                else ef[i+kmaxn]=0;
                            }
                            int L=kmaxn+1,R=kmaxn+n;
                            while(R-L+1>2){
                                if(ef[R]==ef[R-1]){
                                    R-=2;
                                    ef[--L]=ef[R+1];
                                    an.push_back(2);
                                }else{
                                    if(ef[L]==ef[L+1]){
                                        L+=2;
                                        an.push_back(1);
                                        ef[++R]=ef[L-1];
                                    }else{
                                        break;
                                    }
                                }
                            }
                            if(R-L+1==2&&ef[R]==1){
                                cout<<"Yes\n";
                                for(int i:an)cout<<i<<" ";
                                cout<<"\n";gt=1;
                            }
                        }
                    }
                }
                if(!gt){
                    cout<<"No\n";
                    return ;
                }
            }else{
                //1,4,7,10,13
                memset(dp,0,sizeof(dp));
                dp[n+1][m+1][0]=1;
                for(int i=n+1;i>=5;i--){
                    for(int j=m+1;j>=5;j--){
                        for(int e=0;e<2;e++){
                            if(!dp[i][j][e])continue;
                            for(int t=i-1,al=0;t>=(e?i-1:4);t--){
                                al^=a[t];
                                if((i-t)%3==1&&al==b[j-1]){
                                    int f=e|(t==i-1);
                                    if(!dp[t][j-1][f]){
                                        dp[t][j-1][f]=1;
                                        fr[t][j-1][f]=(i<<1)+e;
                                    }
                                }
                            }
                        }
                        
                    }
                }
                cout<<((dp[4][4][0]||dp[4][4][1])?"Yes\n":"No\n");
                if(dp[4][4][0]||dp[4][4][1]){
                    vector<int>A,B;
                    vector<int>C;
                    int i=4,j=4,e=(dp[4][4][0]?0:1);
                    while(i<=n){
                        int ba=i,g=fr[i][j][e];
                        i=g>>1;e=g&1;j++;
                        int u=(i-ba);
                        if(u==1)continue;
                        C.push_back(u);
                    }
                    reverse(C.begin(),C.end());
                    for(int U:C){
                        int u=U;
                        while(u>4){
                            A.push_back(2);
                            A.push_back(2);
                            A.push_back(1);
                            u-=3;
                        }
                        A.push_back(2);
                        A.push_back(2);
                        B.push_back(1);
                    }
                    reverse(B.begin(),B.end());
                    for(int i:A)cout<<i<<" ";
                    for(int i:B)cout<<i<<" ";
                    cout<<"\n";
                }
            }
        }
    }
    return ;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>idT>>T;
    while(T--){
        Solve();
    }
    return 0;
}/*
拼好分：
2^n:获得8
m=1/2:获得16
B性质：获得20
44
*/