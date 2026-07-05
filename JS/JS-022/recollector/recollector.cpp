#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
int c,t,n;
vector<int>ljb[5005];
const int mod1=998244353;
int ksm(long long x,int y){
    long long res=1;
    while(y){
        if(y&1)res=res*x%mod1;
        y>>=1;
        x=x*x%mod1;
    }
    return res;
}
long long ny[5005];
long long u[5005][5005],u1[5005],u2[5005],ans=0;
int sz[5005],len[5005],v[5005],sz1[5005];
void f(int wz,int pa=0){
    memset(u[wz],0,sizeof(u[wz]));
    sz[wz]=0;
    sz1[wz]=0;
    len[wz]=0;
    for(int i=0;i<ljb[wz].size();i++){
        int t=ljb[wz][i];
        if(t!=pa){
            f(t,wz);
            sz1[wz]+=sz1[t];
            len[wz]=max(len[wz],len[t]);
        }
    }

    sz1[wz]++;
    len[wz]++;
    if(len[wz]==1){
        u[wz][1]=1;
    }else{
        memset(u1,0,sizeof(u1));
        u1[0]=1;
        for(int i=0;i<ljb[wz].size();i++){
            int t=ljb[wz][i];
            if(t!=pa){
                for(int j=sz[wz];j>=0;j--){
                    for(int k=1;k<=len[t];k++){
                        u1[j+k]+=u[t][k]*u1[j];
                        u1[j+k]%=mod1;
                    }
                    u1[j]=0;
                }
                sz[wz]+=len[t];
            }
        }
        for(int i=0;i<ljb[wz].size();i++){
            int t=ljb[wz][i];
            if(t!=pa){
                int low=0;
                for(int i=1;i<=len[t];i++){
                    if(u[t][i]){
                        low=i;
                        break;
                    }
                }
                long long ny1=ksm(u[t][low],mod1-2);
                for(int j=0;j<=sz[wz]-len[t];j++){
                    u1[j]=u1[j+low]*ny1%mod1;
                    for(int k=1;k<=len[t];k++){
                        u1[j+k]-=u[t][k]*u1[j];
                        u1[j+k]%=mod1;
                    }
                }
                for(int j=sz[wz]-len[t];j>=0;j--){
                    for(int k=1;k<=len[t];k++){
                        long long v=u1[j]*u[t][k]%mod1*k%mod1*ny[j+k]%mod1;
                        u[wz][k]+=v;
                        u2[t]+=v;
                        u1[j+k]+=u[t][k]*u1[j];
                        u1[j+k]%=mod1;
                    }
                    u1[j]=0;
                }
                u2[t]%=mod1;
                ans+=u2[t]*(sz1[wz]-1-sz1[t]);
                ans%=mod1;
            }
        }
        for(int j=1;j<=len[wz];j++){
            u[wz][j]%=mod1;
        }
        for(int j=len[wz];j>=1;j--){
            u[wz][j]=u[wz][j-1];
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(int i=1;i<=5000;i++){
        ny[i]=ksm(i,mod1-2);
    }
    cin>>c>>t;
    while(t--){
        cin>>n;
        ans=0;
        memset(u2,0,sizeof(u2));
        for(int i=1;i<=n;i++)ljb[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ljb[u].pb(v);
            ljb[v].pb(u);
        }
        f(1);
        if(ans<0)ans+=mod1;
        cout<<ans<<"\n";
    }
    return 0;
}
