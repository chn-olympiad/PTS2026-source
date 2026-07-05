#include<bits/stdc++.h>
using namespace std;
string s;
string ans;
int n,k;
bool sub(string &ss){
    for(int i=0;i+n-1<ss.size();i++) if(ss.substr(i,n)==s) return 1;
    return 0;
}
int ctt(string &ss,string &s){
    int ans=0;
    for(int i=0;i<ss.size();i++) for(int j=1;i+j-1<ss.size();j++) ans+=(ss.substr(i,j)<s);
    return ans;
}
bool check(int len){
    for(int B=0;B<(1<<len);B++){
        string cur="";
        for(int i=0;i<len;i++) if((B>>i)&1) cur+='1';else cur+='0';
        if(sub(cur) and ctt(cur,s)==k){
            swap(ans,cur);
            return 1;
        }
    }
    return 0;
}
void bf(){
    cin>>s;
    for(int len=n;len<=15;len++){
        if(check(len)){
            cout<<ans<<'\n';
            return;
        }
    }
    cout<<"Impossible\n";
}
inline int cac(int x){
    x=min(x,n);
    return x*(x-1)/2+x-(x==n);
}
int f[205][3005],pre[205][3005];
void work(){
    string tt="000000000000000001000010",t="0000000";
    cout<<ctt(tt,t)<<endl;
    tt="00000000000000000010000",t="0000000";
    cout<<ctt(tt,t)<<endl;
    
}
void s0(){
    cin>>s;
    // cout<<"st: "<<k<<endl;
    ans=s;
    int ori=n*(n-1)/2+n-1;
    k-=ori;
    if(k<0){
        cout<<"Impossible\n";
        return;
    }
    if(k==0){
        cout<<ans<<'\n';
        return;
    }
    /*
    0:n-1
    1xxx : n*(n-1)/2+n
    */
    memset(f,0x3f,sizeof(f));
    memset(pre,0,sizeof(pre));
    f[0][0]=0;
    for(int i=1;i<=n+1;i++){
        int val=(i-1)*(i-2)/2+i-1;
        if(i==1) val=n-1;
        else if(i==n+1) val--;
        for(int cnt=0;cnt*val<=k;cnt++){
            for(int j=cnt*val;j<=k;j++){
                if(f[i][j]>f[i-1][j-cnt*val]+i*cnt){
                    f[i][j]=f[i-1][j-cnt*val]+i*cnt;
                    pre[i][j]=cnt;
                }
            }
        }
    }
    if(f[n+1][k]>1e9){
        cout<<"Impossible\n";
        return;
    }
    int cur=k;
    int Wai=0;
    for(int i=n+1;i>=1;i--){
        if(i==1) Wai=pre[i][cur];
        else{
            int val=(i-1)*(i-2)/2+i-1;
            if(i==1) val=n-1;
            else if(i==n+1) val--;
            for(int j=1;j<=pre[i][cur];j++){
                ans+='1';
                for(int l=1;l<i;l++) ans+='0';
            }
            cur-=pre[i][cur]*val;
        }
    }
    while(Wai--) cout<<0;cout<<ans<<'\n';
}
signed main(){
    // work();
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int cas,t;
    cin>>cas>>t;
    while(t--){
        cin>>n>>k;
        // s0();
        if(cas<=3) bf();
        else s0();
    }
    return 0;
}