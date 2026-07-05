#include<bits/stdc++.h>
using namespace std;
int n,m,tp,cnt,len;
string s,t;
bool pd(int len){
    for(int i=1;i<=len-n+1;i++){
        for(int j=i,k=1;k<=n;j++,k++){
            if(t[j]!=s[k]) goto op;
        }
        return 1;
        op:;
    }
    return 0;
}
void dfs(int x){
    if(x>15+1) return ;
    len=x-1;
    if(pd(len)){
        cnt=0;
        for(int i=1;i<=len;i++){
            for(int j=i,k=1;j<=len&&k<=n;j++,k++){
                if(t[j]<s[k]) {cnt+=len-j+1;break;}
                if(t[j]>s[k]) break;
                if(k!=n) cnt++;
            }
        }
        if(cnt==m) return;
    }
    t[x]='0';
    dfs(x+1);
    if(cnt==m) return;
    t[x]='1';
    dfs(x+1);
}
int f[5010][5010],hs[5010],k[5010];
struct node{
    int x,y,ip;
}pre[5010][5010];
void get(int x,int y){
    if(x==0&&y==0) return;
    get(pre[x][y].x,pre[x][y].y);
    cout<<pre[x][y].ip;
}
void solve(){
    cin>>n>>m;
    cin>>s,s=' '+s;
    if(tp<=3){
        t=" ";
        for(int i=1;i<=20;i++) t+=' ';
        dfs(1);
        if(cnt!=m) cout<<"Impossible";
        else for(int i=1;i<=len;i++) cout<<t[i];
        cout<<"\n";
        return;
    }
    if(tp<=6){
        for(int i=0;i<=m;i++){
            hs[i]=1e9;
            for(int j=0;j<=m;j++) f[i][j]=1e9;
        }
        f[0][0]=0;
        for(int i=0;i<=m;i++){
            for(int j=1;j<=m;j++){
                if(f[i][0]>f[i][j]+1){
                    f[i][0]=f[i][j]+1;
                    pre[i][0]={i,j,1};
                }
            }
            for(int j=0;j<=m;j++){
                if(f[i][j]<hs[i]){
                    hs[i]=f[i][j];
                    k[i]=j;
                }
                int val=min(j+1,n-1);
                if(i+val>m||j+1>m) continue;
                if(f[i+val][j+1]>f[i][j]+1){
                    f[i+val][j+1]=f[i][j]+1;
                    pre[i+val][j+1]={i,j,0};
                }
            }
        }
        t=s;
        int cnt=0,len2=n;
        for(int i=1;i<n;i++) cnt+=n-i+1;
        if(cnt>m) return cout<<"Impossible\n",void();
        int len=1e9,ip=n,cf=0;
        while(cnt<m){
            if(len2+1+hs[m-cnt]<len) len=len2+1+hs[m-cnt],ip=len2,cf=m-cnt;
            cnt+=n-1,len2++;
        }
        if(cnt==m){
            if(len2<len){
                len=len2,ip=len2;
                for(int i=1;i<=len;i++) cout<<'0';
                cout<<"\n";
                return;
            }
        }
        for(int i=1;i<=ip;i++) cout<<"0";
        cout<<"1";
        get(cf,k[cf]);
        cout<<"\n";
        // for(int i=1;i<=len;i++) cout<<t[i];
        // cout<<"\n";
        return;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int _;
    cin>>tp>>_;
    while(_--) solve();
    return 0;
}