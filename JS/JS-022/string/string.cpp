#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
int c,t,n,K;
string s;
int u[3005][205][80][2];
int fai[205];
int nxt[205][2];
int de[205][2],de1[205][2];
inline void upd(int &x,int y){
    x=min(x,y);
}
string f(int i2,int j2,int k2,int l2){
    string ans="";
    int v=u[i2][j2][k2][l2];
    for(int i=K;i>=0;i--){
        for(int t=0;t<=1;t++){
            for(int j=n;j>=0;j--){
                int j1=nxt[j][t];
                if(j1!=j2)continue;
                for(int k=78;k>=0;k--){
                    int k1=k+de[j][t];
                    int i1=i+k+de1[j][t];
                    if(i1!=i2||k1!=k2)continue;
                    for(int l=1;l>=0;l--){
                        if(u[i][j][k][l]==v-1){
                            int l1=(l||j1==n);
                            if(l2==l1){
                                i2=i;
                                j2=j;
                                k2=k;
                                l2=l;
                                v--;
                                ans+=(char)(t+'0');
                            }
                        }
                    }
                }
            }
        }
        for(int t=0;t<=1;t++){
            for(int j=n;j>=0;j--){
                int j1=nxt[j][t];
                if(j1!=j2)continue;
                for(int k=0;k>=0;k--){
                    int k1=k+de[j][t];
                    int i1=i+k+de1[j][t];
                    if(i1!=i2||k1!=k2)continue;
                    for(int l=1;l>=0;l--){
                        if(u[i][j][k][l]==v-1){
                            int l1=(l||j1==n);
                            if(l2==l1){
                                i2=i;
                                j2=j;
                                k2=k;
                                l2=l;
                                v--;
                                ans+=(char)(t+'0');
                            }
                        }
                    }
                }
            }
        }

    }
    reverse(&ans[0],&ans[0]+ans.size());
    return ans;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>K>>s;
        memset(u,0x1f,sizeof(u));
        memset(de,0,sizeof(de));
        memset(de1,0,sizeof(de1));
        s=" "+s;
        int l=0;
        fai[1]=0;
        nxt[0][s[1]^48]=1;
        nxt[0][s[1]^49]=0;
        for(int i=2;i<=n;i++){
            while(l&&s[l+1]!=s[i])l=fai[l];
            if(s[l+1]==s[i])l++;
            fai[i]=l;
            nxt[i-1][s[i]^48]=i;
            nxt[i-1][s[i]^49]=nxt[fai[i-1]][s[i]^49];
        }
        nxt[n][0]=nxt[fai[n]][0];
        nxt[n][1]=nxt[fai[n]][1];

        for(int i=0;i<=n;i++){
            int j=i;
            while(j!=0){
                if(j!=n&&s[j+1]=='1')de[i][0]++;
                if(j!=n){
                    if(j+1!=n&&s[j+1]=='1')de1[i][1]++;
                    if(j+1!=n||s[j+1]=='1')de1[i][0]++;
                }
                j=fai[j];
            }
            if(j!=n&&s[j+1]=='1')de[i][0]++;
            if(j!=n){
                if(j+1!=n&&s[j+1]=='1')de1[i][1]++;
                if(j+1!=n||s[j+1]=='1')de1[i][0]++;
            }
        }
        /*
        for(int i=0;i<=n;i++){
            cout<<i<<" "<<nxt[i][0]<<" "<<nxt[i][1]<<" "<<de1[i][0]<<" "<<de1[i][1]<<"???\n";
        }
        //*/
        u[0][0][0][0]=0;
        for(int i=0;i<=K;i++){
            for(int j=0;j<=n;j++){
                for(int k=0;k<=78;k++){
                    for(int l=0;l<=1;l++){
                        if(u[i][j][k][l]<=1000000){
                            for(int t=0;t<=1;t++){
                                int k1=k+de[j][t];
                                int i1=i+k+de1[j][t];
                                int j1=nxt[j][t];
                                int l1=(l||j1==n);
                                if(i1<=K)upd(u[i1][j1][k1][l1],u[i][j][k][l]+1);
                            }
                        }
                    }
                }
            }
            for(int j=0;j<=n;j++){
                for(int k=0;k<=0;k++){
                    for(int l=0;l<=1;l++){
                        if(u[i][j][k][l]<=1000000){
                            for(int t=0;t<=1;t++){
                                int k1=k+de[j][t];
                                int i1=i+k+de1[j][t];
                                int j1=nxt[j][t];
                                int l1=(l||j1==n);
                                if(i1<=K)upd(u[i1][j1][k1][l1],u[i][j][k][l]+1);
                            }
                        }
                    }
                }
            }
        }
        int mi=1000000,i1=K,j1,k1,l1=1;
        for(int j=0;j<=n;j++){
            for(int k=0;k<=78;k++){
                if(u[i1][j][k][l1]<mi){
                    mi=u[i1][j][k][l1];
                    j1=j;
                    k1=k;
                }
            }
        }
        if(mi==1000000){
            cout<<"Impossible\n";
        }else{
            string ans=f(i1,j1,k1,l1);
            cout<<ans<<"\n";
        }
    }
    return 0;
}
