#include<bits/stdc++.h>
using namespace std;
#define rint register int
#define INF 1000000000

int c,t,n,k,len,dp[3005],pre[3005];
string s,res;
inline void dfs(string t){
    if(t.size()==len){
        string c=t;
        t=" "+t;
        bool flag=1;
        for(rint i=1;i+n-1<=len;i++){
            bool f=1;
            for(rint j=1;j<=n;j++){
                if(s[j]!=t[i+j-1]){
                    f=0;
                    break;
                }
            }
            if(f)flag=0;
        }
        if(flag)return ;
        rint ans=0;
        for(rint i=1;i<=len;i++){
            for(rint j=1;j<=n&&i+j-1<=len;j++){
                if(s[j]<t[i+j-1])break;
                if(s[j]>t[i+j-1]){
                    ans+=(len-i+1-j+1);
                    break;
                }
                if(j!=n)ans++;
            }
        }
        if(ans==k)res=c;
        return ;
    }
    dfs(t+'0'),dfs(t+'1');
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c<=3){
        while(t--){
            cin>>n>>k>>s,s=" "+s;
            res="";
            for(len=n;len<=15;len++){
                dfs("");
                if(res!="")break;
            }
            if(res=="")cout<<"Impossible\n";
            else cout<<res<<"\n";
        }
    }else if(c<=6){
        while(t--){
            cin>>n>>k>>s;
            s=" "+s;
            k-=(n-1)*(n-2)/2;
            if(k<0){
                cout<<"Impossible\n";
                continue;
            }
            for(rint i=1;i<=k;i++)dp[i]=INF;
            for(rint i=1,w=1;i<n&&w<=k;i++,w+=i){
                for(rint j=0;j+w<=k;j++){
                    if(dp[j+w]>dp[j]+i+1){
                        dp[j+w]=dp[j]+i+1;
                        pre[j+w]=j;
                    }
                }
            }
            rint res=INF,pos;
            for(rint i=2;(n-1)*i<=k;i++){
                rint w=i+(n-2)+dp[k-(n-1)*i];
                if(w<res)res=w,pos=i;
            }
            for(rint i=1;i<=pos;i++)cout<<0;
            for(rint i=1;i<=n-2;i++)cout<<0;
            rint now=k-(n-1)*pos;
            while(now){
                cout<<1;
                for(rint i=1;i<=dp[now]-dp[pre[now]]-1;i++)cout<<0;
                now=pre[now];
            }
            cout<<"\n";
        }
    }else{
        while(t--){
            cin>>n>>k>>s,s=" "+s;
            res="";
            for(len=n;len<=15;len++){
                dfs("");
                if(res!="")break;
            }
            if(res=="")cout<<"Impossible\n";
            else cout<<res<<"\n";
        }
    }
    return 0;
}