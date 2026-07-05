#include <bits/stdc++.h>
using namespace std;
int calc111(string s,string t){
    int ans=0;
    for(int i=0;i<t.size();i++){
        string nw;
        for(int j=i;j<t.size();j++){
            nw+=t[j];
            if(nw<s)ans++;
        }
    }
    return ans;
}
void slv1(){
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    for(int l=n;l<=15;l++){
        for(int j=0;j<(1<<l);j++){
            string t;
            for(int x=0;x<l;x++)t+=('0'+((j>>x)&1));
            bool ok=0;
            for(int x=0;x+s.size()<=t.size();x++)if(t.substr(x,s.size())==s){
                ok=1;
                break;
            }
            if(ok&&calc111(s,t)==k){
                cout<<t<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
short dp2[2055][55][2055];//len,max0,k
bool From[2055][55][2055];
void slv2(){
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    if(n==1&&k!=0){
        cout<<"Impossible\n";
        return;
    }
    memset(dp2,63,sizeof(dp2));
    for(int i=1;i<=n+k;i++)for(int j=0;j<=n-1;j++)dp2[i][j][k]=i;
    for(int i=n+k-1;i>=n;i--)for(int j=0;j<=n-1;j++)for(int x=0;x<k;x++){
        int ans1=dp2[i+1][0][x];
        int ans2;
        int nj=min(j+1,n-1);
        if(x+nj>k)ans2=10000;
        else ans2=dp2[i+1][nj][x+nj];
        if(ans1<ans2)From[i][j][x]=1;
        else From[i][j][x]=0;
        dp2[i][j][x]=min(ans1,ans2);
    }
    if(dp2[n][n-1][n*(n+1)/2-1]>n+k){
        cout<<"Impossible\n";
        return;
    }
    string ans=s;
    int I=n,J=n-1,K=n*(n+1)/2-1;
    while(dp2[I][J][K]!=I){
        ans+=('0'+From[I][J][K]);
        if(From[I][J][K]==0){
            J=min(J+1,n-1);
            K+=J;
        }else{
            J=0;
        }
        I++;
    }
    cout<<ans<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,tc;
    cin>>c>>tc;
    if(c>=1&&c<=3)while(tc--)slv1();
    else if(c>=4&&c<=6)while(tc--)slv2();
    return 0;
}