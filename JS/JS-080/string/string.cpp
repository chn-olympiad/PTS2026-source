#include<bits/stdc++.h>
using namespace std;
int c,T;
namespace _A{
    inline int oint(string S){
        int res=0;
        for(char ch:S)res=res*3+ch-47;
        for(int i=0;i<18-S.size();i++)res*=3;
        return res;
    }
    void solve(){
        int n,k,o;
        string s;
        cin>>n>>k>>s,o=oint(s);
//        cout<<"----------------\n";
        for(int i=2;i<65535;i++){
            string cur;
            int d=i;
            while(d^1)cur+=(char)((d&1)|48),d>>=1;
            if(cur.size()<n)continue;
            vector<int> strs;
            int len=cur.size();
            for(int i=0;i<len;i++){
                int v=0,g=1;
                for(int i=0;i<18;i++)v*=3,g*=3;
                for(int j=i;j<len;j++)
                    g/=3,v+=(cur[j]-47)*g,strs.push_back(v);
            }
            int cnt=0,fla=0;
            for(int S:strs){
                if(S==o)fla=1;
                if(S<o)cnt++;
            }
            if(fla && cnt==k){
                cout<<cur<<endl;
                return;
            }
        }
        cout<<"Impossible\n";
    }
}
namespace _B{
    const int MC=20,ML=1002;
    int dp[MC+5][2005][2],frm[MC+5][2005][2],g[ML+5];
    void solve(){
        int n,k;
        string s;
        cin>>n>>k>>s;
        if(k<n*(n+1)/2-1){
            cout<<"Impossible\n";
            return;
        }
        if(n==1){
            cout<<"Impossible\n";
            return;
        }
        if(n==2){
            while(k--)cout<<'0';
            cout<<endl;
            return;
        }
        memset(dp,0x3f,sizeof(dp)),memset(frm,0,sizeof(frm)),dp[0][0][0]=g[0]=0;
        for(int i=1;i<ML;i++)g[i]=g[i-1]+min(i,n-1);
        for(int i=0;i<MC;i++)
            for(int len=1;len<ML;len++)
                for(int j=0;j<=k-g[len];j++){
                    int op=len>=n;
                    if(dp[i+1][j+g[len]][op]>dp[i][j][0]+len+1)frm[i+1][j+g[len]][op]=-len,dp[i+1][j+g[len]][op]=dp[i][j][0]+len+1;
                    if(dp[i+1][j+g[len]][1]>dp[i][j][1]+len+1)frm[i+1][j+g[len]][1]=+len,dp[i+1][j+g[len]][1]=dp[i][j][1]+len+1;
                }
        int ans=0x3f3f3f3f;
        for(int i=1;i<=MC;i++)
            ans=min(ans,dp[i][k][1]);
        if(ans>1e9){
            cout<<"Impossible\n";
            return;
        }
        string res;
        for(int i=1;i<=MC;i++)
            if(dp[i][k][1]==ans){
                int curc=k,curo=1;
                for(int j=i;j;j--){
                    int d=frm[j][curc][curo];
                    if(d<0)curo=0,d=-d;
                    curc-=g[d];
                    if(j^i)res+="1";
                    while(d--)res+="0";
                }
                reverse(res.begin(),res.end());
                cout<<res<<endl;
                return; 
            }
    }
}
namespace _C{
    const int MS=20,ML=100,MK=2000;
    int dp[MS+5][ML+5][MK+5][2],frm[MS+5][ML+5][MK+5][2],g[ML+5];
    bool lop[MS+5][ML+5][MK+5][2];
    bool lch[MS+5][ML+5][MK+5][2];
    void solve(){
        int n,k;
        string s;
        cin>>n>>k>>s;
        memset(dp,0x3f,sizeof(dp)),dp[0][0][0][0]=0;
        for(int i=1;i<=ML;i++)g[i]=g[i-1]+max(0,i-n+1);
        for(int i=0;i<MS;i++)
            for(int llen=0;llen<=ML;llen++)
                for(int clen=1;clen+llen<=ML;clen++){
                    int d0=clen*(2*llen+clen+1)/2,d1=d0-g[clen];
                    for(int cnt=0;cnt+d0<=k;cnt++)
                        for(int o=0;o<2;o++)
                            if(dp[i+1][llen+clen][cnt+d0][o]>dp[i][llen][cnt][o]+clen)
                                dp[i+1][llen+clen][cnt+d0][o]=llen+clen,frm[i+1][llen+clen][cnt+d0][o]=clen,lop[i+1][llen+clen][cnt+d0][o]=o,lch[i+1][llen+clen][cnt+d0][o]=0;
                    for(int cnt=0;cnt+d1<=k;cnt++)
                        for(int o=0;o<2;o++)
                            if(dp[i+1][llen+clen][cnt+d1][o|(clen>=n)]>dp[i][llen][cnt][o]+clen)
                                dp[i+1][llen+clen][cnt+d1][o|(clen>=n)]=llen+clen,frm[i+1][llen+clen][cnt+d1][o|(clen>=n)]=clen,lop[i+1][llen+clen][cnt+d1][o|(clen>=n)]=o,lch[i+1][llen+clen][cnt+d1][o|(clen>=n)]=1;
                }
        int ans=0x3f3f3f3f;
        for(int i=1;i<=MS;i++)
            for(int j=0;j<=ML;j++)
                ans=min(ans,dp[i][j][k][1]);
        if(ans>1e9){
            cout<<"Impossible\n";
            return;
        }
        for(int i=1;i<=MS;i++)
            for(int j=0;j<=ML;j++)
                if(dp[i][j][k][1]==ans){
                    int tj=j,tk=k,top=1;
                    string str;
                    for(int ti=i;ti;ti--){
                        int clen=frm[ti][tj][tk][top],lsto=lop[ti][tj][tk][top],lstc=lch[ti][tj][tk][top];
                        tj-=clen,top=lsto;
                        int d0=clen*(2*tj+clen+1)/2,d1=d0-g[clen];
                        if(lstc)tk-=d1;
                        else tk-=d0;
                        while(clen--)str+=(char)(lstc+48);
                    }
                    reverse(str.begin(),str.end()),cout<<str<<endl;
                    return;
                }
    }
}
main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c<=3){
        while(T--)_A::solve();
        return 0;
    }
    if(c<=6){
        while(T--)_B::solve();
        return 0;
    }
    if(c<=9){
        while(T--)_C::solve();
        return 0;
    }
}
//0101000000000000000000000000000000000000000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
//00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
