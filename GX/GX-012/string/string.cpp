#include<bits/stdc++.h>
using namespace std;
const int maxk=2e5+10,inf=0x3f3f3f3f;
int n,k,c,t,dp[maxk],pre[maxk];
string s,st,p;
bool flag;
void dfs(int x,int l){
    if(x==l+1){
        bool f1=false;
        int cnt=0;
        for(int i=0;i+n<=st.length();i++){
            string subs=st.substr(i,n);
            if(subs==s){
                f1=true;
                break;
            }
        }
        for(int len=1;len<=st.length();len++)
            for(int i=0;i+len-1<st.length();i++){
                string subs=st.substr(i,len);
                cnt+=(subs<s);
            }
        if(cnt==k&&f1&&!flag){
            flag=true;
            p=st;
        }
        return;
    }
    st.push_back('0');
    dfs(x+1,l);
    st.pop_back();
    st.push_back('1');
    dfs(x+1,l);
    st.pop_back();
}
void solveA(){
    cin>>t;
    while(t--){
        cin>>n>>k>>s;
        flag=false;
        for(int len=n;len<=15;len++){
            st="";
            dfs(1,len);
            if(flag)
                break;
        }
        if(!flag)
            cout<<"Impossible\n";
        else cout<<p<<"\n";
    }
}
int con(int x){
    if(x<n)
        return (x-1)*x/2;
    int res=0;
    for(int i=1;i<=n-1;i++)
        res+=x-i+1;
    return res;
}
void solveB(){
    cin>>t;
    while(t--){
        memset(dp,0x3f,sizeof(dp));
        memset(pre,0,sizeof(pre));
        cin>>n>>k>>s;
        dp[n*(n+1)/2-1]=n,pre[n*(n+1)/2-1]=n;
        int pos=n;
        while(con(pos)<k)
            pos++;
        for(int i=n*(n+1)/2;i<=k;i++)
            for(int j=1;j<=pos;j++){
                if(dp[i]>dp[i-con(j)]+j+1)
                    pre[i]=j,dp[i]=dp[i-con(j)]+j+1;
                else if(dp[i]==dp[i-con(j)]+j+1)
                    pre[i]=min(pre[i],j);
            }
        if(dp[k]==inf)
            printf("Impossible\n");
        else{
            string t="";
            while(k){
                for(int i=1;i<=pre[k];i++)
                    t.push_back('0');
                t.push_back('1');
                k-=con(pre[k]);
            }
            reverse(t.begin(),t.end());
            cout<<t<<"\n";
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c;
    if(1<=c&&c<=3)
        solveA();
    if(4<=c&&c<=6)
        solveB();
    return 0;
}
//2026lianheshengxuanD1 Goodbye!
