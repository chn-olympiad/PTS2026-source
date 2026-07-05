#include<iostream>
#include<string>
using namespace std;
const int N=2e2+10,inf=1e9,B=15,M=3e3+10;
int c,T,n,k,ret,c0,dp[M],prv[M],tk,stk[N],sidx;
string s,t,r,tmp;
int check(){
    if(t.find(s)==t.npos or t.size()>=ret)return -1;
    int cnt=0;
    for(int i=0;i<t.size();i++){
        tmp="";
        for(int j=i;j<t.size();j++){
            tmp+=t[j];
            cnt+=(tmp<s);
        }
    }
    return cnt;
}
void dfs(int dep){
    if(dep>B or dep>=ret)return;
    int buf=0;
    t+='0';
    buf=check();
    if(buf==k)r=t,ret=r.size();
    if(buf<k and buf+1<ret)dfs(dep+1);
    t.back()='1';
    buf=check();
    if(buf==k)r=t,ret=r.size();
    if(buf<k and buf+1<ret)dfs(dep+1);
    t.pop_back();
}
void run_spec2(){
    r=s;
    c0=r.size();
    k-=c0*(c0+1)/2-1;
    if(k<0){
        cout<<"Impossible\n";
        return;
    }
    if(k>0 and r.size()==1){
        cout<<"Impossible\n";
        return;
    }
    tk=0;
    c0--;
    dp[0]=prv[0]=0;
    for(int i=1;i<=k;i++){
        dp[i]=inf;
        for(int j=1,pt=0;;j++){
            pt+=min(j,c0);
            if(i-pt<0)break;
            if(dp[i-pt]+j+1<dp[i])prv[i]=i-pt,dp[i]=dp[i-pt]+j+1;
        }
    }
    ret=inf;
    while(k>=0){
        if(dp[k]+s.size()<ret)r=s,ret=dp[k]+s.size(),tk=k;
        s+='0';
        k-=c0;
    }
    sidx=0;
    while(1){
        stk[sidx]=tk;
        sidx++;
        if(!tk)break;
        tk=prv[tk];
    }
    sidx--;
    // cout<<r<<'\n';
    for(int i=sidx;i;i--){
        r+='1';
        for(int j=1;j<dp[stk[i-1]]-dp[stk[i]];j++)r+='0';
    }
    cout<<r<<'\n';
}
void run(){
    cin>>n>>k;
    cin>>s;
    r="";
    ret=inf;
    if(c>=4 and c<=6)return run_spec2();
    dfs(1);
    if(ret==inf)cout<<"Impossible\n";
    else cout<<r<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    cin>>c>>T;
    while(T--)run();
}