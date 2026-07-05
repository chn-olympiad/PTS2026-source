#include<bits/stdc++.h>
//#define int long long
//const int mod=998244353;
using namespace std;
int dp[3009][209][139][2];
int zy[3009][209][139][2];
bool lst[3009][209][139][2];
int ys(int k,int len,int c,int fl){
    return fl+2*(c+120*(len+205*k));
}
void js(int num,int &k,int &len,int &c,int &fl){
    fl=num%2;
    num/=2;
    c=num%120;
    num/=120;
    len=num%205;
    num/=205;
    k=num;
}
int ek[2][209];
int ele[2][209];
int ec[2][209];//fl|=,c+=,kk+=c,kk+=,le=
int efl[2][209];
bool s[209];
void _main(){
    memset(dp,0x3f,sizeof(dp));
    memset(ek,0,sizeof(ek));
    memset(ele,0,sizeof(ele));
    memset(ec,0,sizeof(ec));
    memset(efl,0,sizeof(efl));
    int n,k;
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        char t;
        cin>>t;
        s[i]=t-'0';
    }
    for(int x=0;x<=n;x++){
        if(x==n-1){
            efl[s[n]][x]=1;
        }
        for(int j=0;j<=x;j++){
            bool o;
            o=1;
            for(int i=1;i<=j;i++){
                if(s[i]^s[x-j+i]){
                    o=0;
                    break;
                }
            }
            if(!o){
                continue;
            }
            if(x==n&&j==n){
                continue;
            }
            if(s[j+1]){
                ec[0][x]++;
            }
            ele[s[j+1]][x]=j+1;
            if(j<n-1){
                ek[s[j+1]][x]++;
            }
        }
        //cout<<ek[0][x]<<" "<<ele[0][x]<<" "<<ec[0][x]<<" "<<efl[0][x]<<endl;
        //cout<<ek[1][x]<<" "<<ele[1][x]<<" "<<ec[1][x]<<" "<<efl[1][x]<<endl;
    }
    dp[0][0][0][0]=0;
    for(int a=0;a<=k;a++){
        for(int c=0;c<=113;c++){
            for(int fl=0;fl<=1;fl++){
                for(int len=n;len>=0;len--){
                    if(dp[a][len][c][fl]>100000000){
                        continue;
                    }
                    //cout<<a<<" "<<len<<" "<<c<<" "<<fl<<" "<<dp[a][len][c][fl]<<endl;
                    int a1,c1,len1,fl1;
                    a1=a,c1=c,len1=len,fl1=fl;
                    fl1|=efl[0][len];
                    c1+=ec[0][len];
                    a1+=c1;
                    a1+=ek[0][len];
                    len1=ele[0][len];
                    if(a1<=k){
                        if(dp[a][len][c][fl]+1<dp[a1][len1][c1][fl1]){
                            zy[a1][len1][c1][fl1]=ys(a,len,c,fl);
                            dp[a1][len1][c1][fl1]=dp[a][len][c][fl]+1;
                            lst[a1][len1][c1][fl1]=0;
                        }
                    }
                    a1=a,c1=c,len1=len,fl1=fl;
                    fl1|=efl[1][len];
                    c1+=ec[1][len];
                    a1+=c1;
                    a1+=ek[1][len];
                    len1=ele[1][len];
                    if(a1<=k){
                        if(dp[a][len][c][fl]+1<dp[a1][len1][c1][fl1]){
                            zy[a1][len1][c1][fl1]=ys(a,len,c,fl);
                            dp[a1][len1][c1][fl1]=dp[a][len][c][fl]+1;
                            lst[a1][len1][c1][fl1]=1;
                        }
                    }
                }
            }
        }
    }
    int a,b,c,d;
    a=k,d=1,b=c=0;
    for(int i=0;i<=n;i++){
        for(int j=0;j<=113;j++){
            if(dp[k][i][j][1]<dp[a][b][c][d]){
                b=i,c=j;
            }
        }
    }
    if(dp[a][b][c][d]>100000000){
        cout<<"Impossible"<<endl;
        return;
    }
    string ans;
    ans="";
    while(a||b||c||d){
        ans+=char(lst[a][b][c][d]+'0');
        int num;
        num=zy[a][b][c][d];
        js(num,a,b,c,d);
    }
    for(int i=ans.size()-1;i>=0;i--){
        cout<<ans[i];
    }
    cout<<endl;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        _main();
    }
    return 0;
}
