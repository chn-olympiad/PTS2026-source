#include<bits/stdc++.h>
using namespace std;
int C,t,n,k,dp[5000],fa[5000],cnt[5000];
string s;
bool p(string t){
    if(t.find(s)==-1)return 0;
    int cnt=0;
    for(int i=0;i<t.size()&&cnt<=k;i++)
        for(int j=i;j<t.size()&&cnt<=k;j++)
            cnt+=t.substr(i,j-i+1)<s;
    if(cnt!=k)return 0;
    return 1;
}
int mian(){
    cin>>n>>k>>s;
    if(C==1||C==2||C==3){
        for(int i=n;i<=15;i++)
            for(int j=0;j<(1<<i);j++){
                string tmp;
                tmp.resize(i);
                for(int k=0;k<i;k++)tmp[i]=((j>>k)&1)+'0';
                if(p(tmp))return cout<<tmp<<"\n",0;
            }
        return cout<<"Impossible\n",0;
    }
    if(C==4||C==5||C==6||count(s.begin(),s.end(),'0')==n){
        k-=n*(n+1)/2-1;
        if(k<0||n==1)return cout<<"Impossible\n",0;
        for(int i=0;i<=k;i++)dp[i]=1e9,fa[i]=-1;
        for(int i=0;i<=k;i++){
            cnt[i]=0;
            for(int j=1;j<n;j++)
                cnt[i]+=max(0,i-j+1);
        }
        for(int i=0;i*(n-1)<=k;i++)dp[i*(n-1)]=i,fa[i*(n-1)]=-1;
        for(int i=1;i<=k;i++)
            for(int j=1;cnt[j]<=i;j++)
                if(dp[i-cnt[j]]+j+1<dp[i])
                    dp[i]=dp[i-cnt[j]]+j+1,fa[i]=j;
        vector<int> ans;
        int x=k;
        if(dp[x]==1e9)return cout<<"Impossible\n",0;
        while(fa[x]!=-1)ans.push_back(fa[x]),x-=cnt[fa[x]];
        cout<<s;
        for(int i=0;i<x/(n-1);i++)cout<<"0";
        for(auto i:ans){
            cout<<"1";
            for(int j=0;j<i;j++)cout<<"0";
        }
        return cout<<"\n",0;
    }
    ;
    return 0;
}
int main(){
    #ifndef vgnrignbgbnibtngvingvbdgbniv
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    #endif
    cin>>C>>t;
    while(t--)mian();
    return 0;
}